#pragma once
#include "EngineMath.h"
#include "Matrix.h"

struct Vector3
{
	float x, y, z;

	Vector3();
	Vector3(float _x, float _y, float _z);
	Vector3(const Vector3& value);
	Vector3(const XMVECTOR& value);

	// operator =
	Vector3& operator = (const Vector3&  value);
	Vector3& operator = (const XMVECTOR& value);
	Vector3& operator = (float other);

	// operator ==, !=
	bool operator == (const Vector3&  value) const;
	bool operator == (const XMVECTOR& value) const;
	bool operator != (const Vector3&  value) const;
	bool operator != (const XMVECTOR& value) const;

	float& operator [] (int Index);

	// oeprator +
	Vector3 operator + (const Vector3&  value) const;
	Vector3 operator + (const XMVECTOR& value) const;
	Vector3 operator + (const float		other) const;

	// operator +=
	void operator += (const Vector3&  value);
	void operator += (const XMVECTOR& value);
	void operator += (const float     other);

	// operator -
	Vector3 operator - (const Vector3&  value) const;
	Vector3 operator - (const XMVECTOR& value) const;
	Vector3 operator - (const float		other) const;

	// operator -=
	void operator -= (const Vector3&  value);
	void operator -= (const XMVECTOR& value);
	void operator -= (const float     other);

	// operator *
	Vector3 operator * (const Vector3&  value) const;
	Vector3 operator * (const XMVECTOR& value) const;
	Vector3 operator * (const float		other) const;

	// operator *=
	void operator *= (const Vector3&  value);
	void operator *= (const XMVECTOR& value);
	void operator *= (const float     other);

	// operator /
	Vector3 operator / (const Vector3& value) const;
	Vector3 operator / (const XMVECTOR& value) const;
	Vector3 operator / (const float		other) const;

	// operator /=
	void operator /= (const Vector3& value);
	void operator /= (const XMVECTOR& value);
	void operator /= (const float     other);

	// operator ++
	const Vector3& operator ++ ();
	const Vector3& operator ++ (int);

	// operator --
	const Vector3& operator -- ();
	const Vector3& operator -- (int);

	float Length() const;
	float Distance(const Vector3& value) const;
	void  Normalize();
	float Dot(const Vector3& value) const;
	Vector3 Cross(const Vector3& value) const;
	float Angle(const Vector3& value) const;
	Vector3 ConvertAngle() const;

	// w == 0
	Vector3 TransformNormal(const Matrix& matrix) const;
	// w == 1
	Vector3 TransformCoord(const Matrix& matrix) const;

	XMVECTOR Convert() const;
	void Convert(const XMVECTOR& value);

	static Vector3 Normalize(const Vector3& value);
	static Vector3 Zero;
	static Vector3 One;
	static Vector3 Axis[AXIS_MAX];
};

