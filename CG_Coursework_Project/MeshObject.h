#pragma once

#include "Object.h"
#include "Animation.h"
#include "GEMLoader.h"
#include <cassert>

class StaticMeshObject : public Object
{
public:
	StaticMeshObject(Core* core, TextureManager& texture_manager, std::string filename);
};

class AnimatedMeshObject : public Object
{
	AnimationInstance instance;
	Animation animation;
	std::string selected_animation_name;
public:
	AnimatedMeshObject(Core* core, TextureManager& texture_manager, std::string filename, std::string starting_animation_name = "");

	void draw(Core* core, const TextureManager& texture_manager, LightingManager& lightingManager, Camera& camera, float dt);

	void change_animation(std::string name);

protected:

	void addMesh(Core* core, std::vector<ANIMATED_VERTEX> vertices, std::vector <unsigned int> indices)
	{
		std::unique_ptr<Mesh> mesh = std::make_unique<Mesh>();
		mesh->init(core, vertices, indices);
		meshes.push_back(std::move(mesh));
	}
	virtual void update_vs_constant_buffers(Camera& camera) override;
};

class InstancedFoliage : public Object
{
public:
	InstancedFoliage(Core* core, TextureManager& texture_manager, std::string filename, std::vector<INSTANCE> instances);

	void draw(Core* core, const TextureManager& texture_manager, LightingManager& lighting_manager, Camera& camera, float time);

	// Overridden so that w is not updated 
	// (The shader for instances uses the instance buffer for the world matrix's and doesn't include w in the constant buffer)
	void update_vs_constant_buffers(Camera& camera, float time);
};