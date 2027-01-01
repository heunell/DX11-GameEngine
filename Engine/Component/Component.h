#pragma once
#include "../Core/GameInfo.h"

class GameObject;
class Engine;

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

	virtual const char* GetTypeName() const = 0;
	virtual void Update(float deltaTime) {}
	virtual void Save(std::ostream& file, Engine* engine) const {}
	virtual void Load(const std::string& key, std::istream& line, Engine* engine) {}
};

