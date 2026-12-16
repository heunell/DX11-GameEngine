#pragma once
#include "Vector4D.h"

union __declspec(align(16)) Matrix
{
	XMMATRIX matrix;

	struct
	{
		float _11, _12, _13, _14;
		float _21, _22, _23, _24;
		float _31, _32, _33, _34;
		float _41, _42, _43, _44;
	};

	Vector4 value[4];

	Matrix();
	Matrix(const Matrix& _matrix);
	Matrix(const XMMATRIX& _matrix);
	Matrix(Vector4 _value[4]);

	Vector4& operator [] (int Index);
	Matrix operator = (const Matrix& _matrix);
	Matrix operator = (const XMMATRIX& _matrix);
	Matrix operator = (Vector4 _value[4]);

	Matrix operator * (const Matrix&   _matrix) const;
	Matrix operator * (const XMMATRIX& _matrix) const;

	const Matrix& operator *= (const Matrix&   _matrix);
	const Matrix& operator *= (const XMMATRIX& _matrix);

	void Identity();
	void Transpose();
	void Inverse();
	void Scaling(const struct Vector3& _value);
	void Scaling(float x, float y, float z);
	void Scaling(const struct Vector2& _value);
	void Scaling(float x, float y);
	void Rotation(const struct Vector3& _value);
	void Rotation(float x, float y, float z);
	void RotationX(float x);
	void RotationY(float y);
	void RotationZ(float z);
	void RotationQuaternion(const Vector4& quarternion);
	void RotationAxis(const struct Vector3& Axis, float Angle);
	void Translation(const struct Vector3& _value);
	void Translation(float x, float y, float z);
	void Translation(const struct Vector2& _value);
	void Translation(float x, float y);

	static Matrix StaticIdentity();
	static Matrix StaticTranspose(const Matrix& _matrix);
	static Matrix StaticInverse(const Matrix& _matrix);
	static Matrix StaticScaling(const struct Vector3& _value);
	static Matrix StaticScaling(float x, float y, float z);
	static Matrix StaticScaling(const struct Vector2& _value);
	static Matrix StaticScaling(float x, float y);
	static Matrix StaticRotation(const struct Vector3& _value);
	static Matrix StaticRotation(float x, float y, float z);
	static Matrix StaticRotationX(float x);
	static Matrix StaticRotationY(float y);
	static Matrix StaticRotationZ(float z);
	static Matrix StaticRotationQuarternion(const Vector4& quarternion);
	static Matrix StaticRotationAxis(const struct Vector3& Axis, float Angle);
	static Matrix StaticTranslation(const struct Vector3& _value);
	static Matrix StaticTranslation(float x, float y, float z);
	static Matrix StaticTranslation(const struct Vector2& _value);
	static Matrix StaticTranslation(float x, float y);
};
