#pragma once

#include "Object.h"
#include "GEMLoader.h"

class StaticMeshObject : public Object
{
public:
	StaticMeshObject(Core* core, TextureManager& texture_manager, std::string filename) {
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
};

