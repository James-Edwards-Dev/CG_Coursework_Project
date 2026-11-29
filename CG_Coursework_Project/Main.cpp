#include <Windows.h>
#include <fstream>
#include <sstream>

#include "Window.h"
#include "Vectors.h"
#include "Colours.h"
#include "Core.h"
#include "PSOManager.h"

#include "GamesEngineeringBase.h"
#include "ConstantBuffer.h"

extern "C" {
	_declspec (dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

struct PRIM_VERTEX
{
	Vec3 position;
	Colour colour;	
};

class ScreenPrimative {
public:
	ID3D12Resource* vertexBuffer;
	D3D12_VERTEX_BUFFER_VIEW vbView;

	D3D12_INPUT_ELEMENT_DESC inputLayout[2];
	D3D12_INPUT_LAYOUT_DESC inputLayoutDesc;

	ScreenPrimative(Core* core) {
		PRIM_VERTEX vertices[3];
		vertices[0].position = Vec3(0, 1.0f, 0);
		vertices[0].colour = Colour(0, 1.0f, 0, 1.f);
		vertices[1].position = Vec3(-1.0f, -1.0f, 0);
		vertices[1].colour = Colour(1.0f, 0, 0, 1.f);
		vertices[2].position = Vec3(1.0f, -1.0f, 0);

		init(core, &vertices[0], sizeof(PRIM_VERTEX), 3);
	}

	void init(Core* core, void* vertices, int vertexSizeInBytes, int numVertices) {
		// Specity vertex buffer will be in GPU memory heap
		D3D12_HEAP_PROPERTIES heapprops = {};
		heapprops.Type = D3D12_HEAP_TYPE_DEFAULT;
		heapprops.CreationNodeMask = 1;
		heapprops.VisibleNodeMask = 1;

		// Create Vertex Buffer on Heap
		D3D12_RESOURCE_DESC vbDesc = {};
		vbDesc.Width = numVertices * vertexSizeInBytes;
		vbDesc.Height = 1;
		vbDesc.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER;
		vbDesc.DepthOrArraySize = 1;
		vbDesc.MipLevels = 1;
		vbDesc.SampleDesc.Count = 1;
		vbDesc.SampleDesc.Quality = 0;
		vbDesc.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;

		// Allocate memory
		core->device->CreateCommittedResource(&heapprops, D3D12_HEAP_FLAG_NONE, &vbDesc,
			D3D12_RESOURCE_STATE_COMMON, NULL, IID_PPV_ARGS(&vertexBuffer));

		// Copy Vertices to allocated memory
		core->uploadResource(vertexBuffer, vertices, numVertices * vertexSizeInBytes,
			D3D12_RESOURCE_STATE_VERTEX_AND_CONSTANT_BUFFER);

		// Fill in view
		vbView.BufferLocation = vertexBuffer->GetGPUVirtualAddress();
		vbView.StrideInBytes = vertexSizeInBytes;
		vbView.SizeInBytes = numVertices * vertexSizeInBytes;

		// Fill in layout
		inputLayout[0] = { "POSITION" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 };
		inputLayout[1] = { "COLOUR" , 0, DXGI_FORMAT_R32G32B32_FLOAT , 0, D3D12_APPEND_ALIGNED_ELEMENT ,
		D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA , 0 };
		inputLayoutDesc.NumElements = 2;
		inputLayoutDesc.pInputElementDescs = inputLayout;
	}
	void draw(Core* core) 
	{
		core->getCommandList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		core->getCommandList()->IASetVertexBuffers(0, 1, &vbView);
		core->getCommandList()->DrawInstanced(3, 1, 0, 0);
	}
};

std::string read_file(std::string filename) {
	std::ifstream file(filename);
	std::stringstream buffer;
	buffer << file.rdbuf();
	return buffer.str();
}

class PrimativeShader { 
public:
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;

	ScreenPrimative prim;
	PSOManager psos;

	std::string vertexShaderStr;
	std::string pixelShaderStr;

	std::vector<ConstantBuffer> vsConstantBuffers;
	std::vector<ConstantBuffer> psConstantBuffers;

	PrimativeShader(Core* core) : prim(ScreenPrimative(core)) {
		vertexShaderStr = read_file("./VertexShader.hlsl");
		pixelShaderStr = read_file("./PixelShader.hlsl");

		ID3DBlob* status;
		HRESULT hr = D3DCompile(vertexShaderStr.c_str(), strlen(vertexShaderStr.c_str()), NULL,
			NULL, NULL, "VS", "vs_5_0", 0, 0, &vertexShader, &status);

		if (FAILED(hr)){
			MessageBoxA(NULL, (char*)status->GetBufferPointer(), "Vertex shader compilation failed", 0);
		}

		hr = D3DCompile(pixelShaderStr.c_str(), strlen(pixelShaderStr.c_str()), NULL, NULL,
			NULL, "PS", "ps_5_0", 0, 0, &pixelShader, &status);

		if (FAILED(hr)) {
			MessageBoxA(NULL, (char*)status->GetBufferPointer(), "Pixel shader compilation failed", 0);
		}

		reflectShader(core, vertexShader, vsConstantBuffers);
		reflectShader(core, pixelShader, psConstantBuffers);

		psos.createPSO(core, "Triangle", vertexShader, pixelShader, prim.inputLayoutDesc);
	}

	void reflectShader(Core* core, ID3DBlob* shader, std::vector<ConstantBuffer>& constantBuffers) 
	{
		ID3D12ShaderReflection* reflection;
		D3DReflect(shader->GetBufferPointer(), shader->GetBufferSize(), IID_PPV_ARGS(&reflection));
		D3D12_SHADER_DESC desc;
		reflection->GetDesc(&desc);

		for (int i = 0; i < desc.ConstantBuffers; i++) {
			ConstantBuffer buffer;
			ID3D12ShaderReflectionConstantBuffer* constantBuffer = reflection->GetConstantBufferByIndex(i);
			D3D12_SHADER_BUFFER_DESC cbDesc;
			constantBuffer->GetDesc(&cbDesc);
			buffer.name = cbDesc.Name;
			unsigned int totalSize = 0;

			for (int j = 0; j < cbDesc.Variables; j++) {
				ID3D12ShaderReflectionVariable* var = constantBuffer->GetVariableByIndex(j);
				D3D12_SHADER_VARIABLE_DESC vDesc;
				var->GetDesc(&vDesc);
				ConstantBufferVariable bufferVariable;
				bufferVariable.offset = vDesc.StartOffset;
				bufferVariable.size = vDesc.Size;
				buffer.constantBufferData.insert({ vDesc.Name , bufferVariable });
				totalSize += bufferVariable.size;
			}
			buffer.init(core, totalSize);
			constantBuffers.push_back(buffer);
		}
	}

	void apply(Core* core)
	{
		for (int i = 0; i < vsConstantBuffers.size(); i++)
		{
			core->getCommandList()->SetGraphicsRootConstantBufferView(0, vsConstantBuffers[i].getGPUAddress());
			vsConstantBuffers[i].next();
		}
		for (int i = 0; i < psConstantBuffers.size(); i++)
		{
			core->getCommandList()->SetGraphicsRootConstantBufferView(1, psConstantBuffers[i].getGPUAddress());
			psConstantBuffers[i].next();
		}
	}

	void Draw(Core* core, float time, Vec4* lights) {
		core->beginRenderPass();

		psConstantBuffers[0].update("time", &time);
		psConstantBuffers[0].update("lights", lights);

		apply(core);
		psos.bind(core, "Triangle");
		prim.draw(core);
	}
};

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow) 
{
	float WIDTH = 1024;
	float HEIGHT = 1024;

	Window win(WIDTH, HEIGHT, "My Window");
	Core core(win.hwnd, win.width, win.height);

	PrimativeShader shader(&core);

	float time = 0;
	Vec4 lights[4];

	float dt = 0;
	GamesEngineeringBase::Timer timer;
	timer.dt(); // Refresh timer before frame start
	while (true)
	{
		dt = timer.dt();
		time += dt;

		for (int i = 0; i < 4; i++)
		{
			float angle = time + (i * M_PI / 2.0f);
			lights[i] = Vec4(WIDTH / 2.0f + (cosf(angle) * (WIDTH * 0.3f)),
				HEIGHT / 2.0f + (sinf(angle) * (HEIGHT * 0.3f)),
				0, 0);
		}
		
		core.beginFrame();

		shader.Draw(&core, dt, lights);

		win.processMessages();
		if (win.keys[VK_ESCAPE]) break;

		core.finishFrame();
	}
	core.flushGraphicsQueue();
	
	return 0;
}
