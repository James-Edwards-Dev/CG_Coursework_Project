#pragma once

#define _USE_MATH_DEFINES
#include <cmath>
#include <iostream>


class SphericalCoords;

class Vec3
{
public:
	union {
		float v[3];
		struct { float x, y, z; };
	};

	Vec3() : x(0), y(0), z(0) {}
	Vec3(float x, float y, float z)
	{
		this->x = x;
		this->y = y;
		this->z = z;
	}
	Vec3(SphericalCoords sc);

	Vec3 operator +(const Vec3& pVec) const
	{
		return Vec3(v[0] + pVec.v[0], v[1] + pVec.v[1], v[2] + pVec.v[2]);
	}
	Vec3& operator +=(const Vec3& pVec)
	{
		v[0] += pVec.v[0];
		v[1] += pVec.v[1];
		v[2] += pVec.v[2];
		return *this;
	}

	Vec3 operator -(const Vec3& pVec) const
	{
		return Vec3(v[0] - pVec.v[0], v[1] - pVec.v[1], v[2] - pVec.v[2]);
	}
	Vec3& operator -=(const Vec3& pVec)
	{
		v[0] -= pVec.v[0];
		v[1] -= pVec.v[1];
		v[2] -= pVec.v[2];
		return *this;
	}

	Vec3 operator *(const Vec3& pVec) const
	{
		return Vec3(v[0] * pVec.v[0], v[1] * pVec.v[1], v[2] * pVec.v[2]);
	}
	Vec3 operator *=(const Vec3& pVec)
	{
		v[0] *= pVec.v[0];
		v[1] *= pVec.v[1];
		v[2] *= pVec.v[2];
		return *this;
	}
	Vec3 operator *(const float val) const
	{
		return Vec3(v[0] * val, v[1] * val, v[2] * val);
	}
	Vec3 operator *=(const float val)
	{
		v[0] *= val;
		v[1] *= val;
		v[2] *= val;
		return *this;
	}

	Vec3 operator /(const Vec3& pVec) const
	{
		return Vec3(v[0] / pVec.v[0], v[1] / pVec.v[1], v[2] / pVec.v[2]);
	}
	Vec3 operator /=(const Vec3& pVec)
	{
		v[0] /= pVec.v[0];
		v[1] /= pVec.v[1];
		v[2] /= pVec.v[2];
		return *this;
	}
	Vec3 operator /(const float val) const
	{
		return Vec3(v[0] / val, v[1] / val, v[2] / val);
	}
	Vec3 operator /=(const float val)
	{
		v[0] /= val;
		v[1] /= val;
		v[2] /= val;
		return *this;
	}

	Vec3 operator - () const
	{
		return Vec3(-v[0], -v[1], -v[2]);
	}

	float distance_square(const Vec3& other) const {
		return (x - other.x) * (x - other.x) + (y - other.y) * (y - other.y) + (z - other.z) * (z - other.z);
	}
	float distance(const Vec3& other) const {
		return sqrt(distance_square(other));
	}

	float length_sqaure() const {
		return (x * x) + (y * y) + (z * z);
	}
	float length() const {
		return sqrt(length_sqaure());
	}

	Vec3 normalize()
	{
		float len = 1.0f / length();
		return Vec3(x * len, y * len, z * len);
	}
	// Normalize for when length is already known
	Vec3 normalize(float length) {
		float len = 1.0f / length;
		return Vec3(x * len, y * len, z * len);
	}
	float normalize_GetLength()
	{
		float length = this->length();
		float len = 1.0f / length;

		x *= len;
		y *= len;
		z *= len;

		return length;
	}

	float dot(const Vec3& pVec) const
	{
		return x * pVec.x + y * pVec.y + z * pVec.z;
	}
	Vec3 cross(const Vec3& v1) const
	{
		return Vec3(
			v1.y * z - v1.z * y,
			v1.z * x - v1.x * z,
			v1.x * y - v1.y * x);
	}
	//Vec3 max(const Vec3& v1, const Vec3& v2)
	//{
	//	return Vec3(
	//		std::max(v1.v[0], v2.v[0]),
	//		std::max(v1.v[1], v2.v[1]),
	//		std::max(v1.v[2], v2.v[2]));
	//}

	//float max() const
	//{
	//	return std::max(x, std::max(y, z));
	//}
	Vec3 absolute() {
		return Vec3{ abs(x), abs(y), abs(z) };
	}
};

float dot(const Vec3& v1, const Vec3& v2);
Vec3 cross(const Vec3& v1, const Vec3& v2);

struct Vec4 {
	union {
		float v[4];
		struct { float x, y, z, w; };
	};

	Vec4() : x(0), y(0), z(0), w(0) {}
	Vec4(float x, float y, float z, float w)
	{
		this->x = x;
		this->y = y;
		this->z = z;
		this->w = w;
	}

	Vec4 operator +(const Vec4& pVec) const
	{
		return Vec4(v[0] + pVec.v[0], v[1] + pVec.v[1], v[2] + pVec.v[2], v[3] + pVec.v[3]);
	}
	Vec4& operator +=(const Vec4& pVec)
	{
		v[0] += pVec.v[0];
		v[1] += pVec.v[1];
		v[2] += pVec.v[2];
		v[3] += pVec.v[3];
		return *this;
	}

	Vec4 operator -(const Vec4& pVec) const
	{
		return Vec4(v[0] - pVec.v[0], v[1] - pVec.v[1], v[2] - pVec.v[2], v[3] - pVec.v[3]);
	}
	Vec4& operator -=(const Vec4& pVec)
	{
		v[0] -= pVec.v[0];
		v[1] -= pVec.v[1];
		v[2] -= pVec.v[2];
		v[3] -= pVec.v[3];
		return *this;
	}

	Vec4& operator +=(const Vec3& pVec)
	{
		v[0] += pVec.v[0];
		v[1] += pVec.v[1];
		v[2] += pVec.v[2];
		return *this;
	}

	Vec4 division_by_w() {
		return Vec4(x / w, y / w, z / w, 1 / w);
	}
};
