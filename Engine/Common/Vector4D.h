#pragma once
#include "EngineMath.h"

struct Vector4
{
	float x, y, z, w;

	Vector4();
	Vector4(float _x, float _y, float _z, float _w);
	Vector4(const Vector4& value);
	Vector4(const XMVECTOR& value);

	// operator =
	Vector4& operator = (const Vector4&  value);
	Vector4& operator = (const XMVECTOR& value);
	Vector4& operator = (float			 other);

	// operator ==, !=
	bool operator == (const Vector4&  value) const;
	bool operator == (const XMVECTOR& value) const;
	bool operator != (const Vector4&  value) const;
	bool operator != (const XMVECTOR& value) const;

	float& operator [] (int Index);

	// operator +
	Vector4 operator + (const Vector4&  value) const;
	Vector4 operator + (const XMVECTOR& value) const;
	Vector4 operator + (const float	    other) const;

	// operator +=
	Vector4 operator += (const Vector4&  value);
	Vector4 operator += (const XMVECTOR& value);
	Vector4 operator += (const float     other);

	// operator -
	Vector4 operator - (const Vector4&  value) const;
	Vector4 operator - (const XMVECTOR& value) const;
	Vector4 operator - (const float     other) const;

	// operator -=
	Vector4 operator -= (const Vector4&  value);
	Vector4 operator -= (const XMVECTOR& value);
	Vector4 operator -= (const float     other);

	// operator *
	Vector4 operator * (const Vector4&  value) const;
	Vector4 operator * (const XMVECTOR& value) const;
	Vector4 operator * (const float     other) const;

	// operator *=
	Vector4 operator *= (const Vector4&  value);
	Vector4 operator *= (const XMVECTOR& value);
	Vector4 operator *= (const float     other);

	// operator /
	Vector4 operator / (const Vector4&  value) const;
	Vector4 operator / (const XMVECTOR& value) const;
	Vector4 operator / (const float     other) const;

	// operator /=
	Vector4 operator /= (const Vector4&  value);
	Vector4 operator /= (const XMVECTOR& value);
	Vector4 operator /= (const float     other);

	// operator ++
	Vector4 operator ++ ();
	Vector4 operator ++ (int);

	// operator --
	Vector4 operator -- ();
	Vector4 operator -- (int);

	XMVECTOR Convert() const;
	void Convert(const XMVECTOR& value);

	static Vector4 Black;
	static Vector4 White;
	static Vector4 Red;
	static Vector4 Green;
	static Vector4 Blue;
};

