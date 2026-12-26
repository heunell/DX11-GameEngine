#pragma once
#include "../Core/GameInfo.h"

class GameObject;

class Component
{
public:
	Component()			 = default;
	virtual ~Component() = default;

protected:
	GameObject* _owner    = nullptr;
	bool        _isActive = true;

public:
	GameObject* GetOwner() const            { return _owner; }
	void        SetOwner(GameObject* owner) { _owner = owner; }
	void        Destroy()                   { _isActive = false; }
	bool        IsActive() const            { return _isActive; }

	virtual void Update(float deltaTime) {}
};

