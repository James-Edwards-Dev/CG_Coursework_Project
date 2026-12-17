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

#include "Camera.h"

#include "Animation.h"
#include "GEMLoader.h"
#include "LightingManager.h"
#include "TextureManager.h"

#include "PrimativeObject.h"

extern "C" {
	_declspec (dllexport) DWORD NvOptimusEnablement = 0x00000001;
}

// In main "for the moment"
class AnimatedModel {
public:
	std::vector<Mesh*> meshes;
	Animation animation;

	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;

	PSOManager psos;

	std::string vertexShaderStr;
	std::string pixelShaderStr;

	std::vector<ConstantBuffer> vsConstantBuffers;
	std::vector<ConstantBuffer> psConstantBuffers;

	AnimationInstance instance;

	std::map<std::string, int> textureBindPoints;
	std::vector<std::string> textureFilenames;
	std::vector<std::string> normalFilenames;

	Matrix world;

	AnimatedModel(Core* core, TextureManager& texture_manager, std::string filename) {
		GEMLoader::GEMModelLoader loader;
		std::vector <GEMLoader::GEMMesh> gemmeshes;
		GEMLoader::GEMAnimation gemanimation;
		loader.load(filename, gemmeshes, gemanimation);
		for (int i = 0; i < gemmeshes.size(); i++) {
			std::vector <ANIMATED_VERTEX> vertices;
			for (int j = 0; j < gemmeshes[i].verticesAnimated.size(); j++) {
				ANIMATED_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesAnimated[j], sizeof(ANIMATED_VERTEX));
				vertices.push_back(v);
			}
			// Loading Texture and Normal Map
			textureFilenames.push_back(gemmeshes[i].material.find("albedo").getValue());
			texture_manager.load_texture(core, textureFilenames[i]); // If the texture is already loaded this does nothing
			normalFilenames.push_back(gemmeshes[i].material.find("nh").getValue());
			texture_manager.load_texture(core, normalFilenames[i]);

			addMesh(core, vertices, gemmeshes[i].indices);
		}
		// Load bones
		for (int i = 0; i < gemanimation.bones.size(); i++)
		{
			Bone bone;
			bone.name = gemanimation.bones[i].name;
			memcpy(&bone.offset, &gemanimation.bones[i].offset, 16 * sizeof(float));
			bone.parentIndex = gemanimation.bones[i].parentIndex;
			animation.skeleton.bones.push_back(bone);
		}
		// Load animation data
		for (int i = 0; i < gemanimation.animations.size(); i++)
		{
			std::string name = gemanimation.animations[i].name;
			AnimationSequence aseq;
			aseq.ticksPerSecond = gemanimation.animations[i].ticksPerSecond;
			for (int n = 0; n < gemanimation.animations[i].frames.size(); n++)
			{
				AnimationFrame frame;
				for (int index = 0; index < gemanimation.animations[i].frames[n].positions.size(); index++)
				{
					Vec3 p;
					Quaternion q;
					Vec3 s;
					memcpy(&p, &gemanimation.animations[i].frames[n].positions[index], sizeof(Vec3));
					frame.positions.push_back(p);
					memcpy(&q, &gemanimation.animations[i].frames[n].rotations[index], sizeof(Quaternion));
					frame.rotations.push_back(q);
					memcpy(&s, &gemanimation.animations[i].frames[n].scales[index], sizeof(Vec3));
					frame.scales.push_back(s);
				}
				aseq.frames.push_back(frame);
			}
			animation.animations.insert({ name, aseq });
		}
		instance.init(&animation, "Run");
		init(core);
	}

	void addMesh(Core* core, std::vector<ANIMATED_VERTEX> vertices, std::vector <unsigned int> indices)
	{
		Mesh* mesh = new Mesh();
		mesh->init(core, vertices, indices);
		meshes.push_back(mesh);
	}

	void init(Core* core) {
		load_shaders(core);

		psos.createPSO(core, "AnimatedObject", vertexShader, pixelShader, meshes[0]->inputLayoutDesc);
	}

	void load_shaders(Core* core) {
		vertexShaderStr = read_file("./AnimatedObject.hlsl");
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

	void updateTexturePS(Core* core, int heapOffset, std::string name = "tex")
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
	void draw(Core* core, const TextureManager& texture_manager, LightingManager& lightingManager, Camera& camera, float dt)
	{
		instance.update("Run", dt);
		core->beginRenderPass();

		vsConstantBuffers[0].update("W", &world);
		vsConstantBuffers[0].update("VP", &camera.vp);
		vsConstantBuffers[0].update("bones", instance.matrices);

		psConstantBuffers[0].update("INTENSITY", &lightingManager.directional_light.intensity);
		psConstantBuffers[0].update("COLOUR", &lightingManager.directional_light.colour);
		psConstantBuffers[0].update("DIRECTION", &lightingManager.directional_light.direction);

		apply(core);
		psos.bind(core, "AnimatedObject");
		for (int i = 0; i < meshes.size(); i++) {
			updateTexturePS(core, texture_manager.find(textureFilenames[i])->heapOffset);
			updateTexturePS(core, texture_manager.find(normalFilenames[i])->heapOffset, "normal_map");
			meshes[i]->draw(core);
		}
	}
};

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow) 
{
	TextureManager texture_manager;

	Directional_Light directional_light;
	directional_light.intensity = 1.5f;
	directional_light.colour = Vec3(1, 1, 1);
	directional_light.direction = Vec3(0.5f, -1.0f, 0.5);

	LightingManager lighting_manager;
	lighting_manager.init(directional_light);

	float WIDTH = 1024;
	float HEIGHT = 1024;

	Window win(WIDTH, HEIGHT, "My Window");
	Core core(win.hwnd, win.width, win.height);

	Camera camera(WIDTH, HEIGHT, Vec3(0.f, 1.f, -10.f));

	//Cube cube(&core);
	//Plane plane(&core, texture_manager, "./Models/Textures/Textures1_alb.png");
	//plane.world = Matrix::scaling(Vec3(10.f, 1.f, 10.f));

	
	Cube cube(&core, texture_manager, "./Models/Textures/Textures1_alb.png");
	//Sphere sphere(&core);
	//plane.world = Matrix::translation(Vec3(-5.f, 0, 0));
	//sphere.world = Matrix::translation(Vec3(5.f, 0, 0));

	//StaticMesh sm_tree(&core, texture_manager, "./Models/Containers.gem");

	AnimatedModel trex(&core, texture_manager, "./Models/TRex.gem");
	trex.world = Matrix::scaling(Vec3(0.005f, 0.005f, 0.005f));

	float time = 0;

	float dt = 0;
	GamesEngineeringBase::Timer timer;
	timer.dt(); // Refresh timer before frame start
	while (true)
	{
		dt = timer.dt();
		time += dt;

		camera.update(win, dt);
		cube.world = Matrix::rotation_x(time);

		core.beginFrame();

		//cube.draw(&core, time);
		//plane.draw(&core, texture_manager, camera);
		//sphere.draw(&core, time);
		cube.draw(&core, texture_manager, lighting_manager, camera);
		trex.draw(&core, texture_manager, lighting_manager, camera, dt);
		//sm_tree.draw(&core, texture_manager, camera);

		win.processMessages();
		if (win.keys[VK_ESCAPE]) break;

		core.finishFrame();
	}
	core.flushGraphicsQueue();
	
	return 0;
}
