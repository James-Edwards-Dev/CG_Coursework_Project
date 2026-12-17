#pragma once

#include "Object.h"

class PrimativeObject : public Object
{
public:
	void build_object(Core* core, TextureManager& texture_manager, std::string texture_filename, std::string normal_filename);

protected:
	virtual std::vector<STATIC_VERTEX> create_vertices() =0;
	virtual std::vector<unsigned int> create_indices() =0;
};

class Cube : public PrimativeObject
{
public:
	Cube(Core* core, TextureManager& texture_manager, std::string texture_filename, std::string normal_filename = "./Models/Textures/flat_nh.jpg")
	{
		build_object(core, texture_manager, texture_filename, normal_filename);
	}

protected:
	virtual std::vector<STATIC_VERTEX> create_vertices() override;
	virtual std::vector<unsigned int> create_indices() override;
};

