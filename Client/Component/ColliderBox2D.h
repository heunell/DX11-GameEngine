#pragma once
#include "SceneComponent.h"

class ColliderBox2D : public SceneComponent
{
private:
	Vector2 _size = Vector2(1.0f, 1.0f);

public:
	void   SetSize(float width, float height);
	Matrix GetRenderMatrix() const;
};

