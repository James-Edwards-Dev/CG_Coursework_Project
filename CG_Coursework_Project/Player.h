#pragma once

#include "Camera.h"
#include "Window.h"

class Player
{
public:
	Camera camera;

	Vec3 location;
	static constexpr  float camera_y_offset = 1.f;

	float move_speed = 8.f;

	Player(int screen_width, int screen_height, Vec3 location = Vec3(0, 0, 0)) 
	: camera(screen_width, screen_height, location + Vec3(0.f, camera_y_offset, 0))
	{
		this->location = location;
	}

	void update(Window win, float dt) {
		Vec3 camera_forward = camera.get_forward();
		Vec3 camera_right = camera.get_right();

		Vec3 move;
		if (win.keys['W']) { move = move + camera_forward; }
		if (win.keys['S']) { move = move - camera_forward; }
		if (win.keys['D']) { move = move - camera_right; }
		if (win.keys['A']) { move = move + camera_right; }

		float move_length = move.length();
		if (move_length > 0.0f) {
			location += move.normalize(move_length) * dt * move_speed;
			camera.set_location(location + Vec3(0, camera_y_offset, 0));
		}
		camera.update(win);
	}
};

