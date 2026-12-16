#pragma once

#include "Vectors.h"

struct Directional_Light
{
	float intensity;
	Vec3 colour;
	Vec3 direction;
};

class LightingManager 
{
public:
	Directional_Light directional_light;
	
	void init(Directional_Light& directional_light)
	{
		this->directional_light = directional_light;
	}
};