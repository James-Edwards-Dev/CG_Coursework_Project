#pragma once

#include "Vectors.h"

struct Ambient_Light
{
	float intensity;
	Vec3 colour;
};

class LightingManager 
{
public:
	Ambient_Light ambient_light;
	
	void init(float ambient_light_intensity, Vec3 ambient_light_colour)
	{
		ambient_light.intensity = ambient_light_intensity;
		ambient_light.colour = ambient_light_colour;
	}
};