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
	if (win.keys[VK_LEFT]) { rotation.y += dt * 2; }
	if (win.keys[VK_RIGHT]) { rotation.y -= dt * 2; }
	if (win.keys[VK_UP]) { rotation.x += dt; }
	if (win.keys[VK_DOWN]) { rotation.x -= dt; }
	rotation.x = std::clamp(rotation.x, -1.5f, 1.5f); // 1.5f is approximately 85 degrees in radians 

	Vec3 to_offset(
		cos(rotation.x) * sin(rotation.y), 
		sin(rotation.x), 
		cos(rotation.x) * cos(rotation.y));

	Vec3 forward(sin(rotation.y), 0.f, cos(rotation.y));
	Vec3 right(cos(rotation.y), 0.f, -sin(rotation.y));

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

	update_vp();
}

void Camera::update_vp()
{
	Matrix v = Matrix().look_at_matrix(from, to, up);
	Matrix proj = Matrix().projection_matrix(aspect, fov, n, f);
	vp = proj * v;
}
