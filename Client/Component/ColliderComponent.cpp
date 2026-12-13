#include "ColliderComponent.h"

void ColliderComponent::SetColliding(bool isColliding)
{
    _isColliding = isColliding;
}

bool ColliderComponent::IsColliding() const
{
    return _isColliding;
}
