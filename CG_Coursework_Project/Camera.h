#pragma once

#define _USE_MATH_DEFINES
#include <cmath>

#include "Vectors.h"
#include "Maths.h"
#include "Window.h"

class Camera
{
protected:
	Vec3 from;
	Vec3 to;
	Vec3 up = Vec3(0, 1, 0);

	Vec3 rotation;

	float move_speed = 10.f;
	float sensitivity = 0.001f;

	// Number of frames after start before mouse input is tracked
	int mouse_idle_frames = 2; 

public:
	void set_location(Vec3 location);

	float fov;
	void set_fov_degrees(float fov_degrees) {
		fov = fov_degrees * (M_PI / 180.f);
	}
	float n;
	float f;

protected:
	float aspect;

public:
	float get_aspect() const { return aspect; }
	float set_aspect(float width, float height) {
		aspect = width / height;
	}

	Matrix vp;

	Camera(float width, float height, Vec3 location = Vec3(0, 0, 0), float fov_degrees = 45, float n = 0.01f, float f = 1000.f);
	void update(Window& win, float dt);

private:
	void update_location(Window& win, float dt);
	void update_rotation(Window& win);
	void update_vp();
};

