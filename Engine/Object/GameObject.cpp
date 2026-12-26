#include "GameObject.h"

void GameObject::Register(std::unique_ptr<Component> component)
{
	component->SetOwner(this);
	if (!_root)
		_root = dynamic_cast<SceneComponent*>(component.get());
	_components.push_back(std::move(component));
}

bool GameObject::Initialize()
{
	return true;
}

void GameObject::Update(float deltaTime)
{
	if (_lifeSpan > 0.0f)
	{
		_lifeSpan -= deltaTime;
		if (_lifeSpan <= 0.0f)
		{
			Destroy();
			return;
		}
	}

	for (auto& component : _components)
		component->Update(deltaTime);
}

void GameObject::Destroy()
{
	_isActive = false;
}

void GameObject::RemoveComponents()
{
	std::erase_if(_components, [](const std::unique_ptr<Component>& component)
	{
		return !component->IsActive();
	});
}

void GameObject::SetLifeSpan(float lifeSpan)
{
	_lifeSpan = lifeSpan;
}

void GameObject::SetName(const std::string& name)
{
	_name = name;
}

bool GameObject::IsActive() const
{
	return _isActive;
}

Transform* GameObject::GetTransform() const
{
	return _root ? _root->GetTransform() : nullptr;
}

SceneComponent* GameObject::GetRoot() const
{
	return _root;
}

const std::vector<std::unique_ptr<Component>>& GameObject::GetComponents() const
{
	return _components;
}

const std::string& GameObject::GetName() const
{
	return _name;
}
