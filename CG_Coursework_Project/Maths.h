#pragma once

#define _USE_MATH_DEFINES
#include <cmath>
#include <minmax.h>
#include <iostream>
#include "Vectors.h"

template <typename T>
static T lerp(const T a, const T b, float t)
{
	return a * (1.0f - t) + (b * t);
}

class SphericalCoords 
{
public:
	union {
		float sc{ 3 };
		struct { float theta, phi, radius;  };
	};
	SphericalCoords(Vec3 vector) {
		radius = vector.length();
		theta = acos(vector.z / radius);
		phi = atan(vector.y / vector.x);
	}
};

class Matrix
{
public:
	union
	{
		float a[4][4];
		float m[16];
	};

	Matrix() {
		memset(m, 0, sizeof(m));
		a[0][0] = 1;
		a[1][1] = 1;
		a[2][2] = 1;
		a[3][3] = 1;
	}

	float& operator[] (int index)
	{
		return m[index];
	}

	Vec4 mul(const Vec4& v)
	{
		return Vec4(
			(v.x * m[0] + v.y * m[1] + v.z * m[2] + v.w * m[3]),
			(v.x * m[4] + v.y * m[5] + v.z * m[6] + v.w * m[7]),
			(v.x * m[8] + v.y * m[9] + v.z * m[10] + v.w * m[11]),
			(v.x * m[12] + v.y * m[13] + v.z * m[14] + v.w * m[15]));
	}

	Vec3 mulPoint(const Vec3& v) const
	{
		Vec3 v1 = Vec3(
			(v.x * m[0] + v.y * m[1] + v.z * m[2]) + m[3],
			(v.x * m[4] + v.y * m[5] + v.z * m[6]) + m[7],
			(v.x * m[8] + v.y * m[9] + v.z * m[10]) + m[11]);
	}
	Vec3 mulVec(const Vec3& v) const
	{
		return Vec3(
			(v.x * m[0] + v.y * m[1] + v.z * m[2]),
			(v.x * m[4] + v.y * m[5] + v.z * m[6]),
			(v.x * m[8] + v.y * m[9] + v.z * m[10]));
	}

	static Matrix translation(const Vec3& v)
	{
		Matrix matrix;

		matrix.a[0][3] = v.x;
		matrix.a[1][3] = v.y;
		matrix.a[2][3] = v.z;

		return matrix;
	}
	static Matrix scaling(const Vec3& v)
	{
		Matrix matrix;

		matrix.a[0][0] = v.x;
		matrix.a[1][1] = v.y;
		matrix.a[2][2] = v.z;

		return matrix;
	}
	static Matrix scaling(float scalar)
	{
		Matrix matrix;

		matrix.a[0][0] = scalar;
		matrix.a[1][1] = scalar;
		matrix.a[2][2] = scalar;

		return matrix;
	}
	static Matrix rotation_x(float angle) 
	{
		const float cos_angle = cos(angle);
		const float sin_angle = sin(angle);

		Matrix matrix;
		matrix.a[1][1] = cos_angle;
		matrix.a[1][2] = -sin_angle;
		matrix.a[2][1] = sin_angle;
		matrix.a[2][2] = cos_angle;
		return matrix;
	}
	static Matrix rotation_y(float angle)
	{
		const float cos_angle = cos(angle);
		const float sin_angle = sin(angle);

		Matrix matrix;
		matrix.a[0][0] = cos_angle;
		matrix.a[0][2] = sin_angle;
		matrix.a[2][0] = -sin_angle;
		matrix.a[2][2] = cos_angle;
		return matrix;
	}
	static Matrix rotation_z(float angle) 
	{
		const float cos_angle = cos(angle);
		const float sin_angle = sin(angle);

		Matrix matrix;
		matrix.a[0][0] = cos_angle;
		matrix.a[0][1] = -sin_angle;
		matrix.a[1][0] = sin_angle;
		matrix.a[1][1] = cos_angle;
		return matrix;
	}
	static Matrix projection_matrix(float aspect, float fov, float n, float f) {
		Matrix p;
		p.a[0][0] = 1 / (aspect * tan(fov / 2));
		p.a[1][1] = 1 / tan(fov / 2);
		p.a[2][2] = f / (f - n);
		p.a[2][3] = (-f * n) / (f - n);
		p.a[3][2] = 1;
		p.a[3][3] = 0;
		return p;
	}
	static Matrix look_at_matrix(const Vec3& from, const Vec3& to, const Vec3& up) {
		Vec3 direction = (to - from).normalize();
		Vec3 right = cross(up, direction).normalize();
		Vec3 corected_up = cross(direction, right);

		Matrix matrix;
		matrix.a[0][0] = right.x;
		matrix.a[0][1] = right.y;
		matrix.a[0][2] = right.z;
		matrix.a[0][3] = -dot(from, right);
		matrix.a[1][0] = corected_up.x;
		matrix.a[1][1] = corected_up.y;
		matrix.a[1][2] = corected_up.z;
		matrix.a[1][3] = -dot(from, corected_up);
		matrix.a[2][0] = direction.x;
		matrix.a[2][1] = direction.y;
		matrix.a[2][2] = direction.z;
		matrix.a[2][3] = -dot(from, direction);

		return matrix;
	}

	Matrix mul(const Matrix& matrix) const
	{
		Matrix ret;
		ret.m[0] = m[0] * matrix.m[0] + m[1] * matrix.m[4] + m[2] * matrix.m[8] + m[3] * matrix.m[12];
		ret.m[1] = m[0] * matrix.m[1] + m[1] * matrix.m[5] + m[2] * matrix.m[9] + m[3] * matrix.m[13];
		ret.m[2] = m[0] * matrix.m[2] + m[1] * matrix.m[6] + m[2] * matrix.m[10] + m[3] * matrix.m[14];
		ret.m[3] = m[0] * matrix.m[3] + m[1] * matrix.m[7] + m[2] * matrix.m[11] + m[3] * matrix.m[15];
		ret.m[4] = m[4] * matrix.m[0] + m[5] * matrix.m[4] + m[6] * matrix.m[8] + m[7] * matrix.m[12];
		ret.m[5] = m[4] * matrix.m[1] + m[5] * matrix.m[5] + m[6] * matrix.m[9] + m[7] * matrix.m[13];
		ret.m[6] = m[4] * matrix.m[2] + m[5] * matrix.m[6] + m[6] * matrix.m[10] + m[7] * matrix.m[14];
		ret.m[7] = m[4] * matrix.m[3] + m[5] * matrix.m[7] + m[6] * matrix.m[11] + m[7] * matrix.m[15];
		ret.m[8] = m[8] * matrix.m[0] + m[9] * matrix.m[4] + m[10] * matrix.m[8] + m[11] * matrix.m[12];
		ret.m[9] = m[8] * matrix.m[1] + m[9] * matrix.m[5] + m[10] * matrix.m[9] + m[11] * matrix.m[13];
		ret.m[10] = m[8] * matrix.m[2] + m[9] * matrix.m[6] + m[10] * matrix.m[10] + m[11] * matrix.m[14];
		ret.m[11] = m[8] * matrix.m[3] + m[9] * matrix.m[7] + m[10] * matrix.m[11] + m[11] * matrix.m[15];
		ret.m[12] = m[12] * matrix.m[0] + m[13] * matrix.m[4] + m[14] * matrix.m[8] + m[15] * matrix.m[12];
		ret.m[13] = m[12] * matrix.m[1] + m[13] * matrix.m[5] + m[14] * matrix.m[9] + m[15] * matrix.m[13];
		ret.m[14] = m[12] * matrix.m[2] + m[13] * matrix.m[6] + m[14] * matrix.m[10] + m[15] * matrix.m[14];
		ret.m[15] = m[12] * matrix.m[3] + m[13] * matrix.m[7] + m[14] * matrix.m[11] + m[15] * matrix.m[15];
		return ret;
	}

	Matrix operator*(const Matrix& matrix) {
		return mul(matrix);
	}
	void transpose() {
		Matrix matrix;
		matrix.m[0] = a[0][0];
		matrix.m[1] = a[1][0];
		matrix.m[2] = a[2][0];
		matrix.m[3] = a[3][0];
		matrix.m[4] = a[0][1];
		matrix.m[5] = a[1][1];
		matrix.m[6] = a[2][1];
		matrix.m[7] = a[3][1];
		matrix.m[8] = a[0][2];
		matrix.m[9] = a[1][2];
		matrix.m[10] = a[2][2];
		matrix.m[11] = a[3][2];
		matrix.m[12] = a[0][3];
		matrix.m[13] = a[1][3];
		matrix.m[14] = a[2][3];
		matrix.m[15] = a[3][3];

		m[0] = matrix.m[0];
		m[1] = matrix.m[1];
		m[2] = matrix.m[2];
		m[3] = matrix.m[3];
		m[4] = matrix.m[4];
		m[5] = matrix.m[5];
		m[6] = matrix.m[6];
		m[7] = matrix.m[7];
		m[8] = matrix.m[8];
		m[9] = matrix.m[9];
		m[10] = matrix.m[10];
		m[11] = matrix.m[11];
		m[12] = matrix.m[12];
		m[13] = matrix.m[13];
		m[14] = matrix.m[14];
		m[15] = matrix.m[15];
	}

	Matrix invert()
	{
		Matrix inv;
		inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
		inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
		inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
		inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
		inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
		inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
		inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
		inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
		inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
		inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
		inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
		inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
		inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
		inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
		inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
		inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
		float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
		if (det == 0) {
			// Handle this case
		}
		det = 1.0 / det;
		for (int i = 0; i < 16; i++) {
			inv[i] = inv[i] * det;
		}
		return inv;
	}
};
class Quaternion {
public:
	union
	{
		float q[4];
		struct { float x, y, z, w; };
	};
	Quaternion() : x(0), y(0), z(0), w(1) {}
	Quaternion(float a, float b, float c, float d) {
		this->x = a;
		this->y = b;
		this->z = c;
		this->w = d;
	}
	Quaternion operator +(const Quaternion& other) const {
		Quaternion result;
		result.x = x + other.x;
		result.y = y + other.y;
		result.z = z + other.z;
		result.w = w + other.w;
		return result;
	}
	Quaternion operator *(const Quaternion& other) const {
		Quaternion result;
		result.w = w * other.w - x * other.x - y * other.y - z * other.z;
		result.x = w * other.x + x * other.w + y * other.z - z * other.y;
		result.y = w * other.y - x * other.z + y * other.w + z * other.x;
		result.z = w * other.z + x * other.y - y * other.x + z * other.w;
		return result;
	}
	Quaternion& operator *=(const Quaternion& other) {
		*this = *this * other;
		return *this;
	}
	Quaternion operator *(const float& scalar) const {
		Quaternion result;
		result.x = x * scalar;
		result.y = y * scalar;
		result.z = z * scalar;
		result.w = w * scalar;
		return result;
	}
	Quaternion operator - () const
	{
		return Quaternion(-q[0], -q[1], -q[2], -q[3]);
	}
	float dot(const Quaternion& other) const {
		return w * other.w + x * other.x + y * other.y + z * other.z;
	}
	float magnitude() const {
		return sqrt(w * w + x * x + y * y + z * z);
	}
	float angle_between(const Quaternion& other) const {
		return acos(dot(other));
	}
	Quaternion normalize() const {
		float mag = magnitude();
		if (mag > 0.0f) {
			float inverse_mag = 1.0f / mag;
			return *this * inverse_mag;
		}
		return Quaternion();
	}
	Quaternion lerp(Quaternion other, float t) const {
		if (dot(other) < 0.0f) {
			other = -other;
		}
		return *this * (1.0f - t) + other * t;
	}
	static Quaternion lerp(const Quaternion& from, const Quaternion& to, float t) {
		return from.lerp(to, t);
	}

	Quaternion slerp(Quaternion other, float t) const {
		float cosTheta = dot(other);

		if (abs(cosTheta) > 0.99f) {
			return lerp(other, t).normalize();
		}

		if (cosTheta < 0.0f) {
			other = -other;
			cosTheta = -cosTheta;
		}

		float theta = angle_between(other);
		return *this * (sin(theta * (1 - t)) / sin(theta)) + other * (sin(theta * t) / sin(theta));
	}
	static Quaternion slerp(const Quaternion& from, const Quaternion& to, float t) {
		return from.slerp(to, t);
	}
	Matrix toMatrix() {
		float xx = x * x;
		float xy = x * y; 
		float xz = x * z;
		float yy = y * y;
		float yz = y * z;
		float zz = z * z;
		float wx = w * x; 
		float wy = w * y; 
		float wz = w * z;

		Matrix m;
		m[0] = 1 - 2 * (yy + zz); 
		m[1] = 2 * (xy - wz); 
		m[2] = 2 * (xz + wy); 
		m[4] = 2 * (xy + wz); 
		m[5] = 1 - 2 * (xx + zz); 
		m[6] = 2 * (yz - wx); 
		m[8] = 2 * (xz - wy); 
		m[9] = 2 * (yz + wx); 
		m[10] = 1 - 2 * (xx + yy); 
		return m;
	}
};

