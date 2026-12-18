#pragma once
#include "SceneComponent.h"
#include "ColliderComponent.h"

class ColliderBox2D : public ColliderComponent
{
private:
	Vector2 _size = Vector2(1.0f, 1.0f);

public:
	void      SetSize(float width, float height);
	Box2DInfo GetInfo() const;
	bool      Collide(ColliderComponent* other) override;
	Matrix    GetRenderMatrix() const override;

public:
	// Inspector
	const Vector2& GetSize() const;
};

