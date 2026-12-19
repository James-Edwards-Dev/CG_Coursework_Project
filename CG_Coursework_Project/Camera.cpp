#include "Camera.h"

#include <algorithm>

void Camera::set_location(Vec3 location)
{
	from = location;
	to = from + Vec3(0, 0, 1);
}

Camera::Camera(float width, float height, Vec3 location, float fov_degrees, float n, float f)
: aspect(width / height), fov(fov_degrees * (M_PI / 180.0f))
{
	this->n = n;
	this->f = f;

	set_location(location);

	update_vp();
}

void Camera::update(Window& win, float dt)
{
	update_rotation(win);
	update_location(win, dt);
	update_vp();
}

void Camera::update_location(Window& win, float dt)
{
	Vec3 to_offset(
		cos(rotation.y) * sin(rotation.x),
		sin(rotation.y),
		cos(rotation.y) * cos(rotation.x));

	Vec3 forward(sin(rotation.x), 0.f, cos(rotation.x));
	Vec3 right(cos(rotation.x), 0.f, -sin(rotation.x));

	Vec3 move;
	if (win.keys['W']) { move = move + forward; }
	if (win.keys['S']) { move = move - forward; }
	if (win.keys['D']) { move = move - right; }
	if (win.keys['A']) { move = move + right; }

	float move_length = move.length();
	if (move_length > 0.0f) {
		from += move.normalize(move_length) * dt * move_speed;
	}
	to = from + to_offset;
}

void Camera::update_rotation(Window& win)
{
	// If statement ignores the first 2 frames to allow the mouse to update properly
	if (mouse_idle_frames <= 0) {
		rotation.x -= (win.mousex - win.client_centre_x) * sensitivity;
		rotation.y -= (win.mousey - win.client_centre_y) * sensitivity;
	}
	else {
		mouse_idle_frames--;
	}
	rotation.y = std::clamp(rotation.y, -1.5f, 1.5f); // 1.5f is approximately 85 degrees in radians 
}

void Camera::update_vp()
{
	Matrix v = Matrix().look_at_matrix(from, to, up);
	Matrix proj = Matrix().projection_matrix(aspect, fov, n, f);
	vp = proj * v;
}
