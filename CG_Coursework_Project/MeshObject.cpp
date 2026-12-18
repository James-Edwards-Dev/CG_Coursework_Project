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

AnimatedMeshObject::AnimatedMeshObject(Core* core, TextureManager& texture_manager, std::string filename)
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
	instance.init(&animation, "Run");

	init(core, "AnimatedObject", "./AnimatedObject.hlsl", "./StaticObjectPixel.hlsl");
}

// Drawing with animation updates
void AnimatedMeshObject::draw(Core* core, const TextureManager& texture_manager, LightingManager& lightingManager, Camera& camera, float dt)
{
	instance.update("Run", dt);
	Object::draw(core, texture_manager, lightingManager, camera);
}

void AnimatedMeshObject::update_vs_constant_buffers(Camera& camera)
{
	Object::update_vs_constant_buffers(camera); // Updating World and VP using orignal function

	vsConstantBuffers[0].update("bones", instance.matrices);
}

InstancedTrees::InstancedTrees(Core* core, TextureManager& texture_manager, std::string filename, std::vector<INSTANCE> instances)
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
	init(core, "InstancedAlphaTestedObject", "./InstancedVS.hlsl", "./AlphaTestedObjectPS.hlsl");
}

void InstancedTrees::draw_mesh(Core* core, unsigned int mesh_index)
{
	meshes[mesh_index]->draw_instanced(core);
}

void InstancedTrees::update_vs_constant_buffers(Camera& camera)
{
	// Instanced no longer need to W in constant buffer
	vsConstantBuffers[0].update("VP", &camera.vp);
}
