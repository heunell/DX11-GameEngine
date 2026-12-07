#include "Matrix.h"
#include "Vector2D.h"
#include "Vector3D.h"

Matrix::Matrix()
{
    matrix = XMMatrixIdentity();
}

Matrix::Matrix(const Matrix& _matrix)
{
    matrix = _matrix.matrix;
}

Matrix::Matrix(const XMMATRIX& _matrix)
{
    matrix = _matrix;
}

Matrix::Matrix(Vector4 _value[4])
{
    memcpy(value, _value, sizeof(Vector4) * 4);
}

Vector4& Matrix::operator[](int Index)
{
    return value[Index];
}

Matrix Matrix::operator=(const Matrix& _matrix)
{
    matrix = _matrix.matrix;
    return *this;
}

Matrix Matrix::operator=(const XMMATRIX& _matrix)
{
    matrix = _matrix;
    return *this;
}

Matrix Matrix::operator=(Vector4 _value[4])
{
    memcpy(value, _value, sizeof(Vector4) * 4);
    return *this;
}

Matrix Matrix::operator*(const Matrix& _matrix) const
{
    return Matrix(matrix * _matrix.matrix);
}

Matrix Matrix::operator*(const XMMATRIX& _matrix) const
{
    return Matrix(matrix * _matrix);
}

const Matrix& Matrix::operator*=(const Matrix& _matrix)
{
    matrix *= _matrix.matrix;
    return *this;
}

const Matrix& Matrix::operator*=(const XMMATRIX& _matrix)
{
    matrix *= _matrix;
    return *this;
}

void Matrix::Identity()
{
    matrix = XMMatrixIdentity();
}

void Matrix::Transpose()
{
    matrix = XMMatrixTranspose(matrix);
}

void Matrix::Inverse()
{
    XMVECTOR Determinant = XMMatrixDeterminant(matrix);
    matrix = XMMatrixInverse(&Determinant, matrix);
}

void Matrix::Scaling(const Vector3& _value)
{
    matrix = XMMatrixScaling(_value.x, _value.y, _value.z);
}

void Matrix::Scaling(float x, float y, float z)
{
    matrix = XMMatrixScaling(x, y, z);
}

void Matrix::Scaling(const Vector2& _value)
{
    matrix = XMMatrixScaling(_value.x, _value.y, 1.f);
}

void Matrix::Scaling(float x, float y)
{
    matrix = XMMatrixScaling(x, y, 1.f);
}

void Matrix::Rotation(const Vector3& _value)
{
    Vector3 convertRot   = _value.ConvertAngle();
    XMVECTOR quarternion = XMQuaternionRotationRollPitchYaw(convertRot.x, convertRot.y, convertRot.z);
    RotationQuaternion(quarternion);
}

void Matrix::Rotation(float x, float y, float z)
{
    Vector3 _value(x, y, z);
    Vector3 convertRot   = _value.ConvertAngle();
    XMVECTOR quarternion = XMQuaternionRotationRollPitchYaw(convertRot.x, convertRot.y, convertRot.z);
    RotationQuaternion(quarternion);
}

void Matrix::RotationX(float x)
{
    matrix = XMMatrixRotationX(DegToRad(x));
}

void Matrix::RotationY(float y)
{
    matrix = XMMatrixRotationY(DegToRad(y));
}

void Matrix::RotationZ(float z)
{
    matrix = XMMatrixRotationZ(DegToRad(z));
}

void Matrix::RotationQuaternion(const Vector4& quarternion)
{
    matrix = XMMatrixRotationQuaternion(quarternion.Convert());
}

void Matrix::RotationAxis(const Vector3& Axis, float Angle)
{
    matrix = XMMatrixRotationAxis(Axis.Convert(), DegToRad(Angle));
}

void Matrix::Translation(const Vector3& _value)
{
    matrix = XMMatrixTranslation(_value.x, _value.y, _value.z);
}

void Matrix::Translation(float x, float y, float z)
{
    matrix = XMMatrixTranslation(x, y, z);
}

void Matrix::Translation(const Vector2& _value)
{
    matrix = XMMatrixTranslation(_value.x, _value.y, 0.f);
}

void Matrix::Translation(float x, float y)
{
    matrix = XMMatrixTranslation(x, y, 0.f);
}

Matrix Matrix::StaticIdentity()
{
    return XMMatrixIdentity();
}

Matrix Matrix::StaticTranspose(const Matrix& _matrix)
{
    return XMMatrixTranspose(_matrix.matrix);
}

Matrix Matrix::StaticInverse(const Matrix& _matrix)
{
    XMVECTOR Determinant = XMMatrixDeterminant(_matrix.matrix);
    return XMMatrixInverse(&Determinant, _matrix.matrix);
}

Matrix Matrix::StaticScaling(const Vector3& _value)
{
    return XMMatrixScaling(_value.x, _value.y, _value.z);
}

Matrix Matrix::StaticScaling(float x, float y, float z)
{
    return XMMatrixScaling(x, y, z);
}

Matrix Matrix::StaticScaling(const Vector2& _value)
{
    return XMMatrixScaling(_value.x, _value.y, 1.f);
}

Matrix Matrix::StaticScaling(float x, float y)
{
    return XMMatrixScaling(x, y, 1.f);
}

Matrix Matrix::StaticRotation(const Vector3& _value)
{
    XMMATRIX X = XMMatrixRotationX(DegToRad(_value.x));
    XMMATRIX Y = XMMatrixRotationY(DegToRad(_value.y));
    XMMATRIX Z = XMMatrixRotationZ(DegToRad(_value.z));
    return X * Y * Z;
}

Matrix Matrix::StaticRotation(float x, float y, float z)
{
    XMMATRIX X = XMMatrixRotationX(DegToRad(x));
    XMMATRIX Y = XMMatrixRotationY(DegToRad(y));
    XMMATRIX Z = XMMatrixRotationZ(DegToRad(z));
    return X * Y * Z;
}

Matrix Matrix::StaticRotationX(float x)
{
    return XMMatrixRotationX(DegToRad(x));
}

Matrix Matrix::StaticRotationY(float y)
{
    return XMMatrixRotationY(DegToRad(y));
}

Matrix Matrix::StaticRotationZ(float z)
{
    return XMMatrixRotationZ(DegToRad(z));
}

Matrix Matrix::StaticRotationQuarternion(const Vector4& quarternion)
{
    return XMMatrixRotationQuaternion(quarternion.Convert());
}

Matrix Matrix::StaticRotationAxis(const Vector3& Axis, float Angle)
{
    return XMMatrixRotationAxis(Axis.Convert(), DegToRad(Angle));
}

Matrix Matrix::StaticTranslation(const Vector3& _value)
{
    return XMMatrixTranslation(_value.x, _value.y, _value.z);
}

Matrix Matrix::StaticTranslation(float x, float y, float z)
{
    return XMMatrixTranslation(x, y, z);
}

Matrix Matrix::StaticTranslation(const Vector2& _value)
{
    return  XMMatrixTranslation(_value.x, _value.y, 0.f);
}

Matrix Matrix::StaticTranslation(float x, float y)
{
    return  XMMatrixTranslation(x, y, 0.f);
}
