#pragma once

#include "Vectors.h"

struct Directional_Light
{
	float intensity;
	Vec3 colour = Vec3(1, 1, 1);;
	Vec3 direction;
};

struct Ambient_Light
{
	float intensity;
	Vec3 colour = Vec3(1, 1, 1);;
};

class LightingManager 
{
public:
	Directional_Light directional_light;
	Ambient_Light ambient_light;
	
	void init(Ambient_Light& ambient_light, Directional_Light& directional_light)
	{
		this->ambient_light = ambient_light;
		this->directional_light = directional_light;
	}
};