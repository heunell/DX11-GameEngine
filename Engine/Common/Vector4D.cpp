#include "Vector4D.h"

Vector4 Vector4::Black(0.f, 0.f, 0.f, 1.f);
Vector4 Vector4::White(1.f, 1.f, 1.f, 1.f);
Vector4 Vector4::Red  (1.f, 0.f, 0.f, 1.f);
Vector4 Vector4::Green(0.f, 1.f, 0.f, 1.f);
Vector4 Vector4::Blue (0.f, 0.f, 1.f, 1.f);

Vector4::Vector4() : x(0.f), y(0.f), z(0.f), w(0.f)
{}

Vector4::Vector4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w)
{}

Vector4::Vector4(const Vector4& value) : x(value.x), y(value.y), z(value.z), w(value.w)
{}

Vector4::Vector4(const XMVECTOR& value) : x(0.f), y(0.f), z(0.f), w(0.f)
{
	XMStoreFloat4((XMFLOAT4*)this, value);
}

Vector4& Vector4::operator=(const Vector4& value)
{
	x = value.x;
	y = value.y;
	z = value.z;
	w = value.w;
	return *this;
}

Vector4& Vector4::operator=(const XMVECTOR& value)
{
	XMStoreFloat4((XMFLOAT4*)this, value);
	return *this;
}

Vector4& Vector4::operator=(float other)
{
	x = other;
	y = other;
	z = other;
	w = other;
	return *this;
}

bool Vector4::operator==(const Vector4& value) const
{
	return x == value.x && y == value.y && z == value.z && w == value.w;
}

bool Vector4::operator==(const XMVECTOR& value) const
{
	Vector4 value1;
	XMStoreFloat4((XMFLOAT4*)&value1, value);
	return x == value1.x && y == value1.y && z == value1.z && w == value1.w;
}

bool Vector4::operator!=(const Vector4& value) const
{
	return x != value.x || y != value.y || z != value.z || w != value.w;
}

bool Vector4::operator!=(const XMVECTOR& value) const
{
	Vector4 value1;
	XMStoreFloat4((XMFLOAT4*)&value1, value);
	return x != value1.x || y != value1.y || z != value1.z || w != value1.w;
}

float& Vector4::operator[](int Index)
{
	if (Index < 0 || Index > 3)
		assert(false);
	if (Index == 0)
		return x;
	else if (Index == 1)
		return y;
	else if (2 == Index)
		return z;
	return w;
}

Vector4 Vector4::operator+(const Vector4& value) const
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	return Vector4(value1 + value2);
}

Vector4 Vector4::operator+(const XMVECTOR& value) const
{
	return Vector4(Convert() + value);
}

Vector4 Vector4::operator+(const float other) const
{
	return Vector4(x + other, y + other, z + other, w + other);
}

Vector4 Vector4::operator+=(const Vector4& value) 
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	Convert(value1 + value2);
	return *this;
}

Vector4 Vector4::operator+=(const XMVECTOR& value) 
{
	XMVECTOR value1 = Convert();
	Convert(value1 + value);
	return *this;
}

Vector4 Vector4::operator+=(const float other) 
{
	x += other;
	y += other;
	z += other;
	w += other;
	return *this;
}

Vector4 Vector4::operator-(const Vector4& value) const
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	return Vector4(value1 - value2);
}

Vector4 Vector4::operator-(const XMVECTOR& value) const
{
	return Vector4(Convert() - value);
}

Vector4 Vector4::operator-(const float other) const
{
	return Vector4(x - other, y - other, z - other, w - other);
}

Vector4 Vector4::operator-=(const Vector4& value) 
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	Convert(value1 - value2);
	return *this;
}

Vector4 Vector4::operator-=(const XMVECTOR& value) 
{
	XMVECTOR value1 = Convert();
	Convert(value1 - value);
	return *this;
}

Vector4 Vector4::operator-=(const float other) 
{
	x -= other;
	y -= other;
	z -= other;
	w -= other;
	return *this;
}

Vector4 Vector4::operator*(const Vector4& value) const
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	return Vector4(value1 * value2);
}

Vector4 Vector4::operator*(const XMVECTOR& value) const
{
	return Vector4(Convert() * value);
}

Vector4 Vector4::operator*(const float other) const
{
	return Vector4(x * other, y * other, z * other, w * other);
}

Vector4 Vector4::operator*=(const Vector4& value) 
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	Convert(value1 * value2);
	return *this;
}

Vector4 Vector4::operator*=(const XMVECTOR& value) 
{
	XMVECTOR value1 = Convert();
	Convert(value1 * value);
	return *this;
}

Vector4 Vector4::operator*=(const float other) 
{
	x *= other;
	y *= other;
	z *= other;
	w *= other;
	return *this;
}

Vector4 Vector4::operator/(const Vector4& value) const
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	return Vector4(value1 / value2);
}

Vector4 Vector4::operator/(const XMVECTOR& value) const
{
	return Vector4(Convert() / value);
}

Vector4 Vector4::operator/(const float other) const
{
	return Vector4(x / other, y / other, z / other, w / other);
}

Vector4 Vector4::operator/=(const Vector4& value) 
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	Convert(value1 / value2);
	return *this;
}

Vector4 Vector4::operator/=(const XMVECTOR& value) 
{
	XMVECTOR value1 = Convert();
	Convert(value1 / value);
	return *this;
}

Vector4 Vector4::operator/=(const float other) 
{
	x /= other;
	y /= other;
	z /= other;
	w /= other;
	return *this;
}

Vector4 Vector4::operator++()
{
	x += 1.f;
	y += 1.f;
	z += 1.f;
	w += 1.f;
	return *this;
}

Vector4 Vector4::operator++(int)
{
	x += 1.f;
	y += 1.f;
	z += 1.f;
	w += 1.f;
	return *this;
}

Vector4 Vector4::operator--()
{
	x -= 1.f;
	y -= 1.f;
	z -= 1.f;
	w -= 1.f;
	return *this;
}

Vector4 Vector4::operator--(int)
{
	x -= 1.f;
	y -= 1.f;
	z -= 1.f;
	w -= 1.f;
	return *this;
}

XMVECTOR Vector4::Convert() const
{
	return XMLoadFloat4((XMFLOAT4*)this);
}

void Vector4::Convert(const XMVECTOR& value)
{
	XMStoreFloat4((XMFLOAT4*)this, value);
}