#include "Vector3D.h"

Vector3 Vector3::Zero;
Vector3 Vector3::One(1.f, 1.f, 1.f);
Vector3 Vector3::Axis[AXIS_MAX] =
{
	Vector3(1.f, 0.f, 0.f),
	Vector3(0.f, 1.f, 0.f),
	Vector3(0.f, 0.f, 1.f)
};

Vector3::Vector3() : x(0.f), y(0.f), z(0.f) {}

Vector3::Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {}

Vector3::Vector3(const Vector3& value) : x(value.x), y(value.y), z(value.z) {}

Vector3::Vector3(const XMVECTOR& value)
{
	XMStoreFloat3((XMFLOAT3*)this, value);
}

Vector3& Vector3::operator=(const Vector3& value)
{
	x = value.x;
	y = value.y;
	z = value.z;
	return *this;
}

Vector3& Vector3::operator=(const XMVECTOR& value)
{
	XMStoreFloat3((XMFLOAT3*)this, value);
	return *this;
}

Vector3& Vector3::operator=(float other)
{
	x = other;
	y = other;
	z = other;
	return *this;
}

bool Vector3::operator==(const Vector3& value) const
{
	return x == value.x && y == value.y && z == value.z;
}

bool Vector3::operator==(const XMVECTOR& value) const
{
	Vector3 value1;
	XMStoreFloat3((XMFLOAT3*)&value1, value);
	return x == value1.x && y == value1.y && z == value1.z;
}

bool Vector3::operator!=(const Vector3& value) const
{
	return x != value.x || y != value.y || z != value.z;
}

bool Vector3::operator!=(const XMVECTOR& value) const
{
	Vector3 value1;
	XMStoreFloat3((XMFLOAT3*)&value1, value);
	return x != value1.x || y != value1.y || z != value1.z;
}

float& Vector3::operator[](int Index)
{
	if (Index < 0 || Index > 2)
		assert(false);
	if (Index == 0)
		return x;
	else if (Index == 1)
		return y;
	return z;
}

Vector3 Vector3::operator+(const Vector3& value) const
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	return Vector3(value1 + value2);
}

Vector3 Vector3::operator+(const XMVECTOR& value) const
{
	return Vector3(Convert() + value);
}

Vector3 Vector3::operator+(const float other) const
{
	return Vector3(x + other, y + other, z + other);
}

void Vector3::operator+=(const Vector3& value)
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	Convert(value1 + value2);
}

void Vector3::operator+=(const XMVECTOR& value)
{
	XMVECTOR value1 = Convert();
	Convert(value1 + value);
}

void Vector3::operator+=(const float other)
{
	x += other;
	y += other;
	z += other;
}

Vector3 Vector3::operator-(const Vector3& value) const
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	return Vector3(value1 - value2);
}

Vector3 Vector3::operator-(const XMVECTOR& value) const
{
	return Vector3(Convert() - value);
}

Vector3 Vector3::operator-(const float other) const
{
	return Vector3(x - other, y - other, z - other);
}

void Vector3::operator-=(const Vector3& value)
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	Convert(value1 - value2);
}

void Vector3::operator-=(const XMVECTOR& value)
{
	XMVECTOR value1 = Convert();
	Convert(value1 - value);
}

void Vector3::operator-=(const float other)
{
	x -= other;
	y -= other;
	z -= other;
}

Vector3 Vector3::operator*(const Vector3& value) const
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	return Vector3(value1 * value2);
}

Vector3 Vector3::operator*(const XMVECTOR& value) const
{
	return Vector3(Convert() * value);
}

Vector3 Vector3::operator*(const float other) const
{
	return Vector3(x * other, y * other, z * other);
}

void Vector3::operator*=(const Vector3& value)
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	Convert(value1 * value2);
}

void Vector3::operator*=(const XMVECTOR& value)
{
	XMVECTOR value1 = Convert();
	Convert(value1 * value);
}

void Vector3::operator*=(const float other)
{
	x *= other;
	y *= other;
	z *= other;
}

Vector3 Vector3::operator/(const Vector3& value) const
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	return Vector3(value1 / value2);
}

Vector3 Vector3::operator/(const XMVECTOR& value) const
{
	return Vector3(Convert() / value);
}

Vector3 Vector3::operator/(const float other) const
{
	return Vector3(x / other, y / other, z / other);
}

void Vector3::operator/=(const Vector3& value)
{
	XMVECTOR value1 = Convert();
	XMVECTOR value2 = value.Convert();
	Convert(value1 / value2);
}

void Vector3::operator/=(const XMVECTOR& value)
{
	XMVECTOR value1 = Convert();
	Convert(value1 / value);
}

void Vector3::operator/=(const float other)
{
	x /= other;
	y /= other;
	z /= other;
}

const Vector3& Vector3::operator++()
{
	x += 1.f;
	y += 1.f;
	z += 1.f;
	return *this;
}

const Vector3& Vector3::operator++(int)
{
	x += 1.f;
	y += 1.f;
	z += 1.f;
	return *this;
}

const Vector3& Vector3::operator--()
{
	x -= 1.f;
	y -= 1.f;
	z -= 1.f;
	return *this;
}

const Vector3& Vector3::operator--(int)
{
	x -= 1.f;
	y -= 1.f;
	z -= 1.f;
	return *this;
}

float Vector3::Length() const
{
	return XMVectorGetX(XMVector3Length(Convert()));
}

float Vector3::Distance(const Vector3& value) const
{
	Vector3 distance = value - *this;
	return distance.Length();
}

void Vector3::Normalize()
{
	*this = XMVector3Normalize(Convert());
}

float Vector3::Dot(const Vector3& value) const
{
	return XMVectorGetX(XMVector3Dot(Convert(), value.Convert()));
}

Vector3 Vector3::Cross(const Vector3& value) const
{
	return XMVector3Cross(Convert(), value.Convert());
}

float Vector3::Angle(const Vector3& value) const
{
	Vector3 value1 = *this;
	Vector3 value2 = value;
	value1.Normalize();
	value2.Normalize();
	float Angle = value1.Dot(value2);
	Angle = RadToDeg(acosf(Angle));
	return Angle;
}

Vector3 Vector3::ConvertAngle() const
{
	return Vector3(DegToRad(x), DegToRad(y), DegToRad(z));
}

Vector3 Vector3::TransformNormal(const Matrix& matrix) const
{
	return Vector3(XMVector3TransformNormal(Convert(), matrix.matrix));
}

Vector3 Vector3::TransformCoord(const Matrix& matrix) const
{
	return Vector3(XMVector3TransformCoord(Convert(), matrix.matrix));
}

XMVECTOR Vector3::Convert() const
{
	return XMLoadFloat3((XMFLOAT3*)this);
}

void Vector3::Convert(const XMVECTOR& value)
{
	XMStoreFloat3((XMFLOAT3*)this, value);
}

Vector3 Vector3::Normalize(const Vector3& value)
{
	return XMVector3Normalize(value.Convert());
}
