#include "Transform.h"

void Transform::SetPosition(float x, float y, float z)
{
    _position = Vector3(x, y, z);
}

void Transform::SetRotation(float x, float y, float z)
{
    _rotation = Vector3(x, y, z);
}

void Transform::SetScale(float x, float y, float z)
{
    _scale = Vector3(x, y, z);
}

const Vector3& Transform::GetPosition() const
{
    return _position;
}

const Vector3& Transform::GetRotation() const
{
    return _rotation;
}

const Vector3& Transform::GetScale() const
{
    return _scale;
}

Matrix Transform::GetLocalMatrix() const
{
    Matrix scale, rotation, translation; // Matrix 기본 생성자 = 단위 행렬
    scale.Scaling(_scale);
    //rotation.Scaling(_rotation);         // Degree → Radian → Quarternion → Matrix
    rotation.Rotation(_rotation);
    translation.Translation(_position);
    return scale * rotation * translation;
}