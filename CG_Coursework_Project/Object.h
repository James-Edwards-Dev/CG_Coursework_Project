#pragma once

#define _USE_MATH_DEFINES

#include <fstream>
#include <sstream>

#include "Maths.h"

#include "Core.h"
#include "PSOManager.h"
#include "ConstantBuffer.h"
#include "Mesh.h"
#include "LightingManager.h"
#include "TextureManager.h"
#include "Camera.h"

class Object
{
protected:
	PSOManager psos;
	std::string pso_name;

	ID3DBlob* vertexShader;
	ID3DBlob* pixelShader;

	std::string vertexShaderStr;
	std::string pixelShaderStr;

	std::vector<ConstantBuffer> vsConstantBuffers;
	std::vector<ConstantBuffer> psConstantBuffers;

public:
	Matrix world;

protected:
	std::vector<std::unique_ptr<Mesh>> meshes;

	std::map<std::string, int> textureBindPoints;
	std::vector<std::string> textureFilenames;
	std::vector<std::string> normalFilenames;

	STATIC_VERTEX addVertex(Vec3 p, Vec3 n, Vec3 t, float tu, float tv)
	{
		STATIC_VERTEX v;
		v.pos = p;
		v.normal = n;
		v.tangent = Vec4(t.x, t.y, t.z, 1.f);
		v.tu = tu;
		v.tv = tv;
		return v;
	}

	void init(Core* core, std::string pso_name, std::string vs_filename, std::string ps_filename);

	void addMesh(Core* core, std::vector<STATIC_VERTEX> vertices, std::vector <unsigned int> indices);
	void addInstancedMesh(Core* core, std::vector<STATIC_VERTEX> vertices, std::vector <unsigned int> indices, std::vector<INSTANCE> instances);

	void load_shaders(Core* core, std::string vs_filename, std::string ps_filename);

protected:
	void reflectShader(Core* core, ID3DBlob* shader, std::vector<ConstantBuffer>& constantBuffers);

	void updateTexturePS(Core* core, int heapOffset, std::string name = "tex");

	void apply(Core* core);

public:
	void draw(Core* core, const TextureManager& texture_manager, LightingManager& lighting_manager, Camera& camera);

protected:
	virtual void draw_mesh(Core* core, unsigned int mesh_index);

	virtual void update_vs_constant_buffers(Camera& camera)
	{
		vsConstantBuffers[0].update("W", &world);
		vsConstantBuffers[0].update("VP", &camera.vp);
	}

	virtual void update_ps_constant_buffers(LightingManager& lighting_manager)
	{
		psConstantBuffers[0].update("AL_INTENSITY", &lighting_manager.ambient_light.intensity);
		psConstantBuffers[0].update("AL_COLOUR", &lighting_manager.ambient_light.colour);

		psConstantBuffers[0].update("DL_INTENSITY", &lighting_manager.directional_light.intensity);
		psConstantBuffers[0].update("DL_COLOUR", &lighting_manager.directional_light.colour);
		psConstantBuffers[0].update("DL_DIRECTION", &lighting_manager.directional_light.direction);
	}

	std::string read_file(std::string filename) {
		std::ifstream file(filename);
		std::stringstream buffer;
		buffer << file.rdbuf();
		return buffer.str();
	}
};
