#include "Vector2D.h"

Vector2::Vector2() : x(0.f), y(0.f) {}

Vector2::Vector2(float _x, float _y) : x(_x), y(_y) {}

Vector2::Vector2(const Vector2& value): x(value.x), y(value.y) {}

Vector2::Vector2(const XMVECTOR& value)
{
    XMStoreFloat2((XMFLOAT2*)this, value);
}

Vector2& Vector2::operator=(const Vector2& value)
{
    x = value.x;
    y = value.y;
    return *this;
}

Vector2& Vector2::operator=(const XMVECTOR& value)
{
    XMStoreFloat2((XMFLOAT2*)this, value);
    return *this;
}

Vector2& Vector2::operator=(float other)
{
    x = other;
    y = other;
    return *this;
}

bool Vector2::operator==(const Vector2& value) const
{
    return x == value.x && y == value.y;
}

bool Vector2::operator==(const XMVECTOR& value) const
{
    Vector2 other;
    XMStoreFloat2((XMFLOAT2*)&other, value);
    return x == other.x && y == other.y;
}

bool Vector2::operator!=(const Vector2& value) const
{
    return x != value.x || y != value.y;
}

bool Vector2::operator!=(const XMVECTOR& value) const
{
    Vector2 other;
    XMStoreFloat2((XMFLOAT2*)&other, value);
    return x != other.x || y !=other.y;
}

float Vector2::operator[](int Index)
{
    if (Index < 0 || Index > 1)
        assert(false);
    if (Index == 0)
        return x;
    return y;
}

Vector2 Vector2::operator+(const Vector2& value) const
{
    XMVECTOR value1 = Convert();
    XMVECTOR value2 = value.Convert();
    return Vector2(value1 + value2);
}

Vector2 Vector2::operator+(const XMVECTOR& value) const
{
    return Vector2(Convert() + value);
}

Vector2 Vector2::operator+(const float other) const
{
    return Vector2(x + other, y + other);
}

void Vector2::operator+=(const Vector2& value)
{
    XMVECTOR value1 = Convert();
    XMVECTOR value2 = value.Convert();
    Convert(value1 + value2);
}

void Vector2::operator+=(const XMVECTOR& value)
{
    XMVECTOR value1 = Convert();
    Convert(value1 + value);
}

void Vector2::operator+=(const float other)
{
    x += other;
    y += other;
}
// -
Vector2 Vector2::operator-(const Vector2& value) const
{
    XMVECTOR value1 = Convert();
    XMVECTOR value2 = value.Convert();
    return Vector2(value1 - value2);
}

Vector2 Vector2::operator-(const XMVECTOR& value) const
{
    return Vector2(Convert() - value);
}

Vector2 Vector2::operator-(const float other) const
{
    return Vector2(x - other, y - other);
}
// -=
void Vector2::operator-=(const Vector2& value)
{
    XMVECTOR value1 = Convert();
    XMVECTOR value2 = value.Convert();
    Convert(value1 - value2);
}

void Vector2::operator-=(const XMVECTOR& value)
{
    XMVECTOR value1 = Convert();
    Convert(value1 - value);
}

void Vector2::operator-=(const float other)
{
    x -= other;
    y -= other;
}
// *
Vector2 Vector2::operator*(const Vector2& value) const
{
    XMVECTOR value1 = Convert();
    XMVECTOR value2 = value.Convert();
    return Vector2(value1 * value2);
}

Vector2 Vector2::operator*(const XMVECTOR& value) const
{
    return Vector2(Convert() * value);
}

Vector2 Vector2::operator*(const float other) const
{
    return Vector2(x * other, y * other);
}
// *=
void Vector2::operator*=(const Vector2& value)
{
    XMVECTOR value1 = Convert();
    XMVECTOR value2 = value.Convert();
    Convert(value1 * value2);
}

void Vector2::operator*=(const XMVECTOR& value)
{
    XMVECTOR value1 = Convert();
    Convert(value1 * value);
}

void Vector2::operator*=(const float other)
{
    x *= other;
    y *= other;
}
// /
Vector2 Vector2::operator/(const Vector2& value) const
{
    XMVECTOR value1 = Convert();
    XMVECTOR value2 = value.Convert();
    return Vector2(value1 / value2);
}

Vector2 Vector2::operator/(const XMVECTOR& value) const
{
    return Vector2(Convert() / value);
}

Vector2 Vector2::operator/(const float other) const
{
    return Vector2(x / other, y / other);
}
// /=
void Vector2::operator/=(const Vector2& value)
{
    XMVECTOR value1 = Convert();
    XMVECTOR value2 = value.Convert();
    Convert(value1 / value2);
}

void Vector2::operator/=(const XMVECTOR& value)
{
    XMVECTOR value1 = Convert();
    Convert(value1 / value);
}

void Vector2::operator/=(const float other)
{
    x /= other;
    y /= other;
}
// ++
const Vector2& Vector2::operator++()
{
    x += 1.f;
    y += 1.f;
    return *this;
}

const Vector2& Vector2::operator++(int)
{
    x += 1.f;
    y += 1.f;
    return *this;
}
// --
const Vector2& Vector2::operator--()
{
    x -= 1.f;
    y -= 1.f;
    return *this;
}

const Vector2& Vector2::operator--(int)
{
    x -= 1.f;
    y -= 1.f;
    return *this;
}

float Vector2::Length() const
{
    return XMVectorGetX(XMVector2Length(Convert()));
}

float Vector2::Distance(const Vector2& value) const
{
    Vector2 distance = value - *this;
    return distance.Length();
}

float Vector2::Dot(const Vector2& value) const
{
    return XMVectorGetX(XMVector2Dot(Convert(), value.Convert()));
}

float Vector2::Angle(const Vector2& value) const
{
    Vector2 value1 = *this;
    Vector2 value2 = value;
    value1.Normalize();
    value2.Normalize();
    float angle = value1.Dot(value2);
    angle = RadToDeg(acosf(angle));
    return angle;
}

void Vector2::Normalize()
{
    *this = XMVector2Normalize(Convert());
}

XMVECTOR Vector2::Convert() const
{
    return XMLoadFloat2((XMFLOAT2*)this);
}

void Vector2::Convert(const XMVECTOR& value)
{
    XMStoreFloat2((XMFLOAT2*)this, value);
}
