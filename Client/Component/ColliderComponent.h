#pragma once
#include "SceneComponent.h"

class ColliderComponent : public SceneComponent
{
private:
	bool _isColliding = false; // 이번 프레임에 무언가와 겹쳤는지 (디버그 색)

public:
	void SetColliding(bool isColliding);
	bool IsColliding() const;

	virtual bool Collide(ColliderComponent* other) = 0; // 모양별로 판정
};

