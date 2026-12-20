#include "Camera.h"

#include <algorithm>

void Camera::set_location(Vec3 location)
{
	from = location;
}

Camera::Camera(float width, float height, Vec3 location, float fov_degrees, float n, float f)
: aspect(width / height), fov(fov_degrees * (M_PI / 180.0f))
{
	this->n = n;
	this->f = f;

	look_direction = Vec3(0, 0, 1);
	forward = Vec3(0, 0, 1);
	right = Vec3(1, 0, 0);

	set_location(location);

	update_vp();
}

void Camera::update(Window& win)
{
	update_rotation(win);

	look_direction = Vec3(
		cos(rotation.y) * sin(rotation.x),
		sin(rotation.y),
		cos(rotation.y) * cos(rotation.x));

	forward = Vec3(sin(rotation.x), 0.f, cos(rotation.x));
	right = Vec3(cos(rotation.x), 0.f, -sin(rotation.x));

	update_vp();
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

	to = from + look_direction;
}

void Camera::update_vp()
{
	Matrix v = Matrix().look_at_matrix(from, to, up);
	Matrix proj = Matrix().projection_matrix(aspect, fov, n, f);
	vp = proj * v;
}
