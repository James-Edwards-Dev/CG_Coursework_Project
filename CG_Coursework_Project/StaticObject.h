#pragma once

#define _USE_MATH_DEFINES

#include "Mesh.h"

#include <cmath>

#include "PSOManager.h"
#include "ConstantBuffer.h"

#include <fstream>
#include <sstream>
#include "Maths.h"
#include "TextureManager.h"

class StaticObject
{
public:
	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;

	PSOManager psos;

	std::string vertexShaderStr;
	std::string pixelShaderStr;

	std::vector<ConstantBuffer> vsConstantBuffers;
	std::vector<ConstantBuffer> psConstantBuffers;

	Matrix world;
	Matrix vp;

	std::vector<Mesh*> meshes;

	std::map<std::string, int> textureBindPoints;
	std::vector<std::string> textureFilenames;

	STATIC_VERTEX addVertex(Vec3 p, Vec3 n, float tu, float tv)
	{
		STATIC_VERTEX v;
		v.pos = p;
		v.normal = n;
		v.tangent = Vec4(0, 0, 0, 1.0f); // For now
		v.tu = tu;
		v.tv = tv;
		return v;
	}

	void init(Core* core) {
		load_shaders(core);

		psos.createPSO(core, "StaticObject", vertexShader, pixelShader, meshes[0]->inputLayoutDesc);
	}

	void init(Core* core, std::vector<STATIC_VERTEX> vertices, std::vector <unsigned int> indices) {
		addMesh(core, vertices, indices);

		init(core);
	}

	void addMesh(Core* core, std::vector<STATIC_VERTEX> vertices, std::vector <unsigned int> indices)
	{
		Mesh* mesh = new Mesh();
		mesh->init(core, vertices, indices);
		meshes.push_back(mesh);
	}

	void load_shaders(Core* core) {
		vertexShaderStr = read_file("./StaticObjectVertex.hlsl");
		pixelShaderStr = read_file("./StaticObjectPixel.hlsl");

		ID3DBlob* status;
		HRESULT hr = D3DCompile(vertexShaderStr.c_str(), strlen(vertexShaderStr.c_str()), NULL,
			NULL, NULL, "VS", "vs_5_0", 0, 0, &vertexShader, &status);

		if (FAILED(hr)) {
			MessageBoxA(NULL, (char*)status->GetBufferPointer(), "Vertex shader compilation failed", 0);
		}

		hr = D3DCompile(pixelShaderStr.c_str(), strlen(pixelShaderStr.c_str()), NULL, NULL,
			NULL, "PS", "ps_5_0", 0, 0, &pixelShader, &status);

		if (FAILED(hr)) {
			MessageBoxA(NULL, (char*)status->GetBufferPointer(), "Pixel shader compilation failed", 0);
		}

		reflectShader(core, vertexShader, vsConstantBuffers);
		reflectShader(core, pixelShader, psConstantBuffers);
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

		for (int i = 0; i < desc.BoundResources; i++)
		{
			D3D12_SHADER_INPUT_BIND_DESC bindDesc;
			reflection->GetResourceBindingDesc(i, &bindDesc);
			if (bindDesc.Type == D3D_SIT_TEXTURE)
			{
				textureBindPoints.insert({ bindDesc.Name , bindDesc.BindPoint });
			}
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

	void updateTexturePS(Core* core, int heapOffset, std::string name = "Tex")
	{
		UINT bindPoint = textureBindPoints[name];
		D3D12_GPU_DESCRIPTOR_HANDLE handle = core->srvHeap.gpuHandle;
		handle.ptr = handle.ptr + (UINT64)(heapOffset - bindPoint) * (UINT64)core->srvHeap.incrementSize;
		core->getCommandList()->SetGraphicsRootDescriptorTable(2, handle);
	}

	std::string read_file(std::string filename) {
		std::ifstream file(filename);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}

	void draw(Core* core, const TextureManager& texture_manager, float t)
	{
		core->beginRenderPass();

		Vec3 from = Vec3(11 * cos(t), 5, 11 * sinf(t));
		Matrix v = Matrix().look_at_matrix(from, Vec3(0, 1, 0), Vec3(0, 1, 0));
		Matrix proj = Matrix().projection_matrix(1.0f, 45.0f * (M_PI / 180.f), 0.001f, 1000.f);
		vp = proj * v;

		vsConstantBuffers[0].update("W", &world);
		vsConstantBuffers[0].update("VP", &vp);

		apply(core);
		psos.bind(core, "StaticObject");
		for (int i = 0; i < meshes.size(); i++) {
			updateTexturePS(core, texture_manager.find(textureFilenames[i])->heapOffset);
			meshes[i]->draw(core);
		}
	}
};

class Plane : public StaticObject
{
public:
	Plane(Core* core);
};

class Cube : public StaticObject
{
public:
	Cube(Core* core);
};

class Sphere : public StaticObject
{
public:
	Sphere(Core* core, int rings = 16, int segments = 16, float radius = 1);
};

class StaticMesh : public StaticObject
{
public:
	StaticMesh(Core* core, TextureManager& texture_manager, std::string filename);
};