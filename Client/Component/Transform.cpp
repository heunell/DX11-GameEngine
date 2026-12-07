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

//const DirectX::XMFLOAT3& Transform::GetPosition() const
//{
//    return _position;
//}
//
//const DirectX::XMFLOAT3& Transform::GetRotation() const
//{
//    return _rotation;
//}
//
//const DirectX::XMFLOAT3& Transform::GetScale() const
//{
//    return _scale;
//}
//
//DirectX::XMMATRIX Transform::GetLocalMatrix() const
//{
//    using namespace DirectX;
//    return XMMatrixScaling(_scale.x, _scale.y, _scale.z)
//         * XMMatrixRotationRollPitchYaw(_rotation.x, _rotation.y, _rotation.z)
//         * XMMatrixTranslation(_position.x, _position.y, _position.z);
//}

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