#pragma once
#include "../Core/GameInfo.h"

class Transform
{
private:
	//DirectX::XMFLOAT3 _position = { 0.0f, 0.0f, 0.0f };
	//DirectX::XMFLOAT3 _rotation = { 0.0f, 0.0f, 0.0f }; // radian
	//DirectX::XMFLOAT3 _scale    = { 1.0f, 1.0f, 1.0f };

	Vector3 _position = Vector3(0.0f, 0.0f, 0.0f);
	Vector3 _rotation = Vector3(0.0f, 0.0f, 0.0f); // degree
	Vector3 _scale	  = Vector3(1.0f, 1.0f, 1.0f);

public:
	void SetPosition(float x, float y, float z = 0.0f);
	void SetRotation(float x, float y, float z);
	void SetScale(float x, float y, float z = 1.0f);
	
	//const DirectX::XMFLOAT3& GetPosition() const;
	//const DirectX::XMFLOAT3& GetRotation() const;
	//const DirectX::XMFLOAT3& GetScale()    const;
	//DirectX::XMMATRIX GetLocalMatrix() const;
	
	const Vector3& GetPosition() const;
	const Vector3& GetRotation() const;
	const Vector3& GetScale()	 const;
	Matrix GetLocalMatrix()		 const;
};

