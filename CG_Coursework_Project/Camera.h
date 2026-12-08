#pragma once

#define _USE_MATH_DEFINES
#include <cmath>

#include "Vectors.h"
#include "Maths.h"
#include "Window.h"

class Camera
{
public:
	Vec3 from = Vec3(0, 0, -10);
	Vec3 to = from + Vec3(0, 0, 1);
	Vec3 up = Vec3(0, 1, 0);

	float aspect = 1.0;
	float fov = 45.0f * (M_PI / 180.f);
	float n = 0.001f;
	float f = 1000.f;

	Matrix vp;

	Camera();
	void update(Window& win, float dt);

private:
	void update_vp();
};

