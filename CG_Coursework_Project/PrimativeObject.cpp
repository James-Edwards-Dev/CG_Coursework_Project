#include "PrimativeObject.h"

void PrimativeObject::build_object(Core* core, TextureManager& texture_manager, std::string texture_filename, std::string normal_filename)
{
	textureFilenames.push_back(texture_filename);
	texture_manager.load_texture(core, texture_filename);
	normalFilenames.push_back(normal_filename);
	texture_manager.load_texture(core, normal_filename);

	std::vector<STATIC_VERTEX> vertices = create_vertices();
	std::vector<unsigned int> indices = create_indices();

	addMesh(core, vertices, indices);
	init(core, "StaticObject", "./StaticObjectVertex.hlsl", "./StaticObjectPixel.hlsl");
}

