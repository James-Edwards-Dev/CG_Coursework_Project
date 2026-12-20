#pragma once

#include "Camera.h"
#include "Window.h"

class Player
{
public:
	Camera camera;

	Vec3 location;
	static constexpr  float camera_y_offset = 1.f;

	Player(int screen_width, int screen_height, Vec3 location = Vec3(0, 0, 0)) 
	: camera(screen_width, screen_height, location + Vec3(0.f, camera_y_offset, 0))
	{
		this->location = location;
	}

	void update(Window win, float dt) {
		camera.update(win, dt);
	}
};

