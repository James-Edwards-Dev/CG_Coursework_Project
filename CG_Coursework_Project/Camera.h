#pragma once

#define _USE_MATH_DEFINES
#include <cmath>

#include "Vectors.h"
#include "Maths.h"

class Camera
{
public:
	Vec3 from = Vec3(10.0f, 5.0f, 0.0f);
	Vec3 to = Vec3(0, 1, 0);
	Vec3 up = Vec3(0, 1, 0);

	float aspect = 1.0;
	float fov = 45.0f * (M_PI / 180.f);
	float n = 0.001f;
	float f = 1000.f;

	Matrix vp;

	Camera();
	void update(float time);

private:
	void update_vp();
};

