#include "Camera.h"

Camera::Camera()
{
	update_vp();
}

void Camera::update(float time)
{
	from = Vec3(11 * cos(time), 5, 11 * sinf(time));

	update_vp();
}

void Camera::update_vp()
{
	Matrix v = Matrix().look_at_matrix(from, to, up);
	Matrix proj = Matrix().projection_matrix(aspect, fov, n, f);
	vp = proj * v;
}
