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
