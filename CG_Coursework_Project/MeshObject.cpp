#include "MeshObject.h"

StaticMeshObject::StaticMeshObject(Core* core, TextureManager& texture_manager, std::string filename)
{
	GEMLoader::GEMModelLoader loader;
	std::vector <GEMLoader::GEMMesh> gemmeshes;
	loader.load(filename, gemmeshes);
	for (int i = 0; i < gemmeshes.size(); i++) {
		std::vector <STATIC_VERTEX> vertices;
		for (int j = 0; j < gemmeshes[i].verticesStatic.size(); j++)
		{
			STATIC_VERTEX v;
			memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
			vertices.push_back(v);
		}
		textureFilenames.push_back(gemmeshes[i].material.find("albedo").getValue());
		texture_manager.load_texture(core, textureFilenames[i]); // If the texture is already loaded this does nothing
		normalFilenames.push_back(gemmeshes[i].material.find("nh").getValue());
		texture_manager.load_texture(core, normalFilenames[i]);

		addMesh(core, vertices, gemmeshes[i].indices);
	}
	init(core, "StaticObject", "./StaticObjectVertex.hlsl", "./StaticObjectPixel.hlsl");
}

AnimatedMeshObject::AnimatedMeshObject(Core* core, TextureManager& texture_manager, std::string filename, std::string starting_animation_name)
{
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
	if (starting_animation_name == "") {
		selected_animation_name = animation.animations.begin()->first;
	}
	else {
		selected_animation_name = starting_animation_name;
		assert(animation.animations.contains(selected_animation_name));
	}
	
	instance.init(&animation, selected_animation_name);

	init(core, "AnimatedObject", "./AnimatedObject.hlsl", "./StaticObjectPixel.hlsl");
}

// Drawing with animation updates
void AnimatedMeshObject::draw(Core* core, const TextureManager& texture_manager, LightingManager& lightingManager, Camera& camera, float dt)
{
	instance.update(selected_animation_name, dt);
	Object::draw(core, texture_manager, lightingManager, camera);
}

void AnimatedMeshObject::change_animation(std::string animation_name)
{
	assert(animation.animations.contains(animation_name));

	if (selected_animation_name == animation_name) return;
	selected_animation_name = animation_name;
}

void AnimatedMeshObject::update_vs_constant_buffers(Camera& camera)
{
	Object::update_vs_constant_buffers(camera); // Updating World and VP using orignal function

	vsConstantBuffers[0].update("bones", instance.matrices);
}

InstancedFoliage::InstancedFoliage(Core* core, TextureManager& texture_manager, std::string filename, std::vector<INSTANCE> instances)
{
	GEMLoader::GEMModelLoader loader;
	std::vector <GEMLoader::GEMMesh> gemmeshes;
	loader.load(filename, gemmeshes);
	for (int i = 0; i < gemmeshes.size(); i++) {
		std::vector <STATIC_VERTEX> vertices;
		for (int j = 0; j < gemmeshes[i].verticesStatic.size(); j++)
		{
			STATIC_VERTEX v;
			memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
			vertices.push_back(v);
		}
		textureFilenames.push_back(gemmeshes[i].material.find("albedo").getValue());
		texture_manager.load_texture(core, textureFilenames[i]);
		normalFilenames.push_back(gemmeshes[i].material.find("nh").getValue());
		texture_manager.load_texture(core, normalFilenames[i]);

		addInstancedMesh(core, vertices, gemmeshes[i].indices, instances);
	}
	init(core, "InstancedAlphaTestedObject", "./InstancedFoliageVS.hlsl", "./AlphaTestedObjectPS.hlsl");
}

void InstancedFoliage::draw(Core* core, const TextureManager& texture_manager, LightingManager& lighting_manager, Camera& camera, float time)
{
	core->beginRenderPass();

	update_vs_constant_buffers(camera, time);
	update_ps_constant_buffers(lighting_manager);

	apply(core);
	psos.bind(core, pso_name);
	for (int i = 0; i < meshes.size(); i++) {
		updateTexturePS(core, texture_manager.find(textureFilenames[i])->heapOffset);
		meshes[i]->draw_instanced(core);
	}
}

void InstancedFoliage::update_vs_constant_buffers(Camera& camera, float time)
{
	// Instanced no longer need to W in constant buffer
	vsConstantBuffers[0].update("VP", &camera.vp);

	// 0.5f - 0.5f * cos(time) is a curve from 0 and 1 where if time is 0 output is 0.
	// The divide afterward reduces the angle so the animation is more suttle
	float rotation_angle = (0.5f - 0.5f * cos(time)) / 15.f; // Angle of the rotations used in the vertex animation

	Matrix rotation_x = Matrix::rotation_x(rotation_angle);
	Matrix rotation_z = Matrix::rotation_z(-rotation_angle / 2);

	Matrix vertex_animation_matrix = rotation_x * rotation_z;
	vsConstantBuffers[0].update("VertexAnimationMatrix", &vertex_animation_matrix);
}
