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
	for (auto& component : _components)
		component->Update(deltaTime);
}

Transform* GameObject::GetTransform() const
{
	return _root ? _root->GetTransform() : nullptr;
}

const std::vector<std::unique_ptr<Component>>& GameObject::GetComponents() const
{
	return _components;
}