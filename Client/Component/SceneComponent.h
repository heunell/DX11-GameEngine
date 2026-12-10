#pragma once
#include "Component.h"
#include "Transform.h"

class SceneComponent : public Component
{
private:
	Transform		         _transform;
	SceneComponent*          _parent	 = nullptr; // 소유가 아니라 관계만 기록 (소유는 GameObject)
	std::string              _layerName  = "Default";

public:
	Transform* GetTransform();
	Matrix GetWorldMatrix() const;
	void SetParent(SceneComponent* parent);
	void SetLayerName(const std::string& layerName);
	const std::string& GetLayerName() const;
};

