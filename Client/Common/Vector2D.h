#pragma once
#include <math.h>
#include "EngineMath.h"

struct Vector2
{
	float x, y;
	
	Vector2();
	Vector2(float _x, float _y);
	Vector2(const Vector2& value);
	Vector2(const XMVECTOR& value);

	// operator = 
	Vector2& operator = (const Vector2&  value);
	Vector2& operator = (const XMVECTOR& value);
	Vector2& operator = (float			 other);

	// operator ==, !=
	bool operator == (const Vector2&  value) const;
	bool operator == (const XMVECTOR& value) const;
	bool operator != (const Vector2&  value) const;
	bool operator != (const XMVECTOR& value) const;
	
	float operator [](int Index);

	// operator +
	Vector2 operator + (const Vector2&  value) const;
	Vector2 operator + (const XMVECTOR& value) const;
	Vector2 operator + (const float		other) const;

	// operator +=
	void operator += (const Vector2&  value);
	void operator += (const XMVECTOR& value);
	void operator += (const float	  other);

	// operator -
	Vector2 operator - (const Vector2&  value) const;
	Vector2 operator - (const XMVECTOR& value) const;
	Vector2 operator - (const float		other) const;

	// operator -=
	void operator -= (const Vector2&  value);
	void operator -= (const XMVECTOR& value);
	void operator -= (const float	  other);

	// operator *
	Vector2 operator * (const Vector2&  value) const;
	Vector2 operator * (const XMVECTOR& value) const;
	Vector2 operator * (const float		other) const;

	// operator *=
	void operator *= (const Vector2&  value);
	void operator *= (const XMVECTOR& value);
	void operator *= (const float	  other);

	// operator /
	Vector2 operator / (const Vector2&  value) const;
	Vector2 operator / (const XMVECTOR& value) const;
	Vector2 operator / (const float		other) const;

	// operator /=
	void operator /= (const Vector2&  value);
	void operator /= (const XMVECTOR& value);
	void operator /= (const float	  other);

	// operator ++
	const Vector2& operator ++();
	const Vector2& operator ++(int);

	// operator --
	const Vector2& operator --();
	const Vector2& operator --(int);

	float Length() const;
	float Distance(const Vector2& value) const;
	float Dot(const Vector2& value) const;
	float Angle(const Vector2& value) const;

	void Normalize();

	XMVECTOR Convert() const;
	void Convert(const XMVECTOR& value);
};