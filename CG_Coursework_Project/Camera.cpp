#include "Camera.h"

Camera::Camera()
{
	update_vp();
}

void Camera::update(Window& win, float dt)
{
	if (win.keys['W']) {
		from = from + Vec3(0, 0, dt);
	}
	else if (win.keys['S']) {
		from = from + Vec3(0, 0, -dt);
	}
	if (win.keys['A']) {
		from = from + Vec3(dt, 0, 0);
	}
	else if (win.keys['D']) {
		from = from + Vec3(-dt, 0, 0);
	}
	to = from + Vec3(0, 0, 1);

	update_vp();
}

void Camera::update_vp()
{
	Matrix v = Matrix().look_at_matrix(from, to, up);
	Matrix proj = Matrix().projection_matrix(aspect, fov, n, f);
	vp = proj * v;
}
