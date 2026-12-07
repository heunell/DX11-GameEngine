#pragma once
#include "../Core/GameInfo.h"

class Transform
{
private:
	Vector3 _position = Vector3(0.0f, 0.0f, 0.0f);
	Vector3 _rotation = Vector3(0.0f, 0.0f, 0.0f); // degree
	Vector3 _scale	  = Vector3(1.0f, 1.0f, 1.0f);

public:
	void SetPosition(float x, float y, float z = 0.0f);
	void SetRotation(float x, float y, float z);
	void SetScale(float x, float y, float z = 1.0f);

	const Vector3& GetPosition() const;
	const Vector3& GetRotation() const;
	const Vector3& GetScale()	 const;
	Matrix GetLocalMatrix()		 const;
};

