#pragma once

#include "Object.h"

class Skybox : public Object
{
public:
	Skybox(Core* core, TextureManager& texture_manager, std::string texture_filename) 
	{
		textureFilenames.push_back(texture_filename);
		texture_manager.load_texture(core, texture_filename);

		std::vector<STATIC_VERTEX> vertices = create_vertices();
		std::vector<unsigned int> indices = create_indices();

		addMesh(core, vertices, indices);
		init(core, "StaticObject", "./StaticObjectVertex.hlsl", "./UnlitObjectPS.hlsl");
	}

protected:
	std::vector<STATIC_VERTEX> create_vertices() 
	{
		// Useful for UV's
		constexpr float one_third = 1.f / 3;
		constexpr float two_thirds = one_third * 2;

		std::vector<STATIC_VERTEX> vertices;
		Vec3 p0 = Vec3(-1.0f, -1.0f, -1.0f);
		Vec3 p1 = Vec3(1.0f, -1.0f, -1.0f);
		Vec3 p2 = Vec3(1.0f, 1.0f, -1.0f);
		Vec3 p3 = Vec3(-1.0f, 1.0f, -1.0f);
		Vec3 p4 = Vec3(-1.0f, -1.0f, 1.0f);
		Vec3 p5 = Vec3(1.0f, -1.0f, 1.0f);
		Vec3 p6 = Vec3(1.0f, 1.0f, 1.0f);
		Vec3 p7 = Vec3(-1.0f, 1.0f, 1.0f);

		float u_min = 0.0;
		float u_max = 0.25f;
		float v_min = one_third;
		float v_max = two_thirds;

		u_min = 0.25f;
		u_max = 0.50f;
		Vec3 normal = Vec3(0.0f, 0.0f, 1.0f);
		Vec3 tangent = Vec3(1.0f, 0.0f, 0.0f);
		vertices.push_back(addVertex(p0, normal, tangent, u_max, v_max));
		vertices.push_back(addVertex(p1, normal, tangent, u_min, v_max));
		vertices.push_back(addVertex(p2, normal, tangent, u_min, v_min));
		vertices.push_back(addVertex(p3, normal, tangent, u_max, v_min));

		u_min = 0.75f;
		u_max = 1.00f;
		normal = Vec3(0.0f, 0.0f, -1.0f);
		tangent = Vec3(-1.0f, 0.0f, 0.0f);
		vertices.push_back(addVertex(p5, normal, tangent, u_max, v_max));
		vertices.push_back(addVertex(p4, normal, tangent, u_min, v_max));
		vertices.push_back(addVertex(p7, normal, tangent, u_min, v_min));
		vertices.push_back(addVertex(p6, normal, tangent, u_max, v_min));

		u_min = 0.50f;
		u_max = 0.75f;
		normal = Vec3(1.0f, 0.0f, 0.0f);
		tangent = Vec3(0.0f, 0.0f, -1.0f);
		vertices.push_back(addVertex(p4, normal, tangent, u_max, v_max));
		vertices.push_back(addVertex(p0, normal, tangent, u_min, v_max));
		vertices.push_back(addVertex(p3, normal, tangent, u_min, v_min));
		vertices.push_back(addVertex(p7, normal, tangent, u_max, v_min));

		u_min = 0.00f;
		u_max = 0.25f;
		normal = Vec3(-1.0f, 0.0f, 0.0f);
		tangent = Vec3(0.0f, 0.0f, 1.0f);
		vertices.push_back(addVertex(p1, normal, tangent, u_max, v_max));
		vertices.push_back(addVertex(p5, normal, tangent, u_min, v_max));
		vertices.push_back(addVertex(p6, normal, tangent, u_min, v_min));
		vertices.push_back(addVertex(p2, normal, tangent, u_max, v_min));

		u_min = 0.25f;
		u_max = 0.50f;
		v_min = 0.0f;
		v_max = one_third;
		normal = Vec3(0.0f, -1.0f, 0.0f);
		tangent = Vec3(1.0f, 0.0f, 0.0f);
		vertices.push_back(addVertex(p3, normal, tangent, u_max, v_max));
		vertices.push_back(addVertex(p2, normal, tangent, u_min, v_max));
		vertices.push_back(addVertex(p6, normal, tangent, u_min, v_min));
		vertices.push_back(addVertex(p7, normal, tangent, u_max, v_min));

		v_min = two_thirds;
		v_max = 1.0f;
		normal = Vec3(0.0f, 1.0f, 0.0f);
		tangent = Vec3(1.0f, 0.0f, 0.0f);
		vertices.push_back(addVertex(p4, normal, tangent, u_max, v_max));
		vertices.push_back(addVertex(p5, normal, tangent, u_min, v_max));
		vertices.push_back(addVertex(p1, normal, tangent, u_min, v_min));
		vertices.push_back(addVertex(p0, normal, tangent, u_max, v_min));

		return vertices;
	}

	std::vector<unsigned int> create_indices() 
	{
		std::vector <unsigned int> indices;
		indices.push_back(0); indices.push_back(1); indices.push_back(2);
		indices.push_back(0); indices.push_back(2); indices.push_back(3);
		indices.push_back(4); indices.push_back(5); indices.push_back(6);
		indices.push_back(4); indices.push_back(6); indices.push_back(7);
		indices.push_back(8); indices.push_back(9); indices.push_back(10);
		indices.push_back(8); indices.push_back(10); indices.push_back(11);
		indices.push_back(12); indices.push_back(13); indices.push_back(14);
		indices.push_back(12); indices.push_back(14); indices.push_back(15);
		indices.push_back(16); indices.push_back(17); indices.push_back(18);
		indices.push_back(16); indices.push_back(18); indices.push_back(19);
		indices.push_back(20); indices.push_back(21); indices.push_back(22);
		indices.push_back(20); indices.push_back(22); indices.push_back(23);

		return indices;
	}

	virtual void update_ps_constant_buffers(LightingManager& lighting_manager) override {
		// Pixel shader has no constant buffers to update
	}
};