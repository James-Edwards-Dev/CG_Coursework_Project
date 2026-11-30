#include "Vectors.h"
#include "Maths.h"

Vec3::Vec3(SphericalCoords sc)
{
	x = sc.radius * sin(sc.theta) * cos(sc.phi);
	y = sc.radius * sin(sc.theta) * sin(sc.phi);
	z = sc.radius * cos(sc.theta);
}

float dot(const Vec3& v1, const Vec3& v2)
{
	return v1.dot(v2);
}

Vec3 cross(const Vec3& v1, const Vec3& v2)
{
	return v1.cross(v2);
}

//Vec4 Vec4::convert_to_screenspace(const Camera& camera) const
//{
//	Matrix projection_matrix;
//	projection_matrix = projection_matrix.projection_matrix(camera);
//
//	Vec4 pc = projection_matrix.mul(*this);
//	pc = pc.division_by_w();
//
//	Vec4 v;
//	v.x = ((pc.x + 1) / 2) * camera.get_width();
//	v.y = (1 - (pc.y + 1) / 2) * camera.get_height();
//	v.z = pc.z;
//	v.w = pc.w;
//
//	return v;
//}
