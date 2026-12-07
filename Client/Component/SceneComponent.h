#pragma once
#include "Component.h"
#include "Transform.h"

class SceneComponent : public Component
{
private:
	Transform		_transform;
	SceneComponent* _parent		= nullptr; // 소유가 아니라 관계만 기록 (소유는 GameObject)

public:
	Transform* GetTransform();
	void SetParent(SceneComponent* parent);

	//DirectX::XMMATRIX GetWorldMatrix() const;

	Matrix GetWorldMatrix() const;
};

