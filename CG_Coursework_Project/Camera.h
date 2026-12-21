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

	Vec3 look_direction;
	Vec3 forward;
	Vec3 right;

public:
	float get_aspect() const { return aspect; }
	float set_aspect(float width, float height) {
		aspect = width / height;
	}

	Vec3 get_forward() const { return forward; }
	Vec3 get_right() const { return right; }
	Vec3 get_look_direction() const { return look_direction; }

	Matrix vp;

	Camera(float width, float height, Vec3 location = Vec3(0, 0, 0), float fov_degrees = 45, float n = 0.01f, float f = 1000.f);
	void update(Window& win);

private:
	void update_rotation(Window& win);
public:
	void update_vp();
};

