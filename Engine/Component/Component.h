#pragma once
#include "../Core/GameInfo.h"

class GameObject;

class Component
{
public:
	Component()			 = default;
	virtual ~Component() = default;

protected:
	GameObject* _owner = nullptr;

public:
	void        SetOwner(GameObject* owner) { _owner = owner; }
	GameObject* GetOwner() const            { return _owner; }
	
	virtual void Update(float deltaTime) {}
};

