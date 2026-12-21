#pragma once

#include "MeshObject.h"

class Enemy 
{
public: 
	AnimatedMeshObject mesh_object;

	Matrix rotation_and_scale;
	Vec3 location;

	const float attack_range = 50.f;

	Enemy(Core* core, TextureManager& texture_manager)
	: mesh_object(core, texture_manager, "./Models/Soldier2.gem", "idle")
	{
		rotation_and_scale = Matrix::rotation_y(2 * M_PI / 3) * Matrix::scaling(0.007f);
	}

	void update(const Vec3& player_location) 
	{
		mesh_object.world = Matrix::translation(Vec3(location)) * rotation_and_scale;

		if (location.distance_square(player_location) <= attack_range) {
			mesh_object.change_animation("firing rifle");
		}
		else {
			mesh_object.change_animation("idle");
		}
	}
};
