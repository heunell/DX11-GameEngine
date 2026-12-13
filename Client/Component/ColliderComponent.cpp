#include "ColliderComponent.h"

void ColliderComponent::ResetCollision()
{
    _prevColliders.swap(_currentColliders); // 이번 → 지난(복사 없이 교환)
    _currentColliders.clear();
}

void ColliderComponent::AddCollision(ColliderComponent* other)
{
    _currentColliders.push_back(other);
}

void ColliderComponent::CallCollisionCallback()
{
    // 이번에 있고 지난번에 없음 → Enter
    for (auto* other : _currentColliders)
    {
        bool isNew = std::find(_prevColliders.begin(), _prevColliders.end(), other) == _prevColliders.end();
        if (isNew && _enterCallback)
            _enterCallback(other);
    }
    // 지난번에 있고 이번에 없음 → Exit
    for (auto* other : _prevColliders)
    {
        bool isOld = std::find(_currentColliders.begin(), _currentColliders.end(), other) == _currentColliders.end();
        if (isOld && _exitCallback)
            _exitCallback(other);
    }
}

void ColliderComponent::SetEnterCallback(std::function<void(ColliderComponent*)> callback)
{
    _enterCallback = std::move(callback);
}

void ColliderComponent::SetExitCallback(std::function<void(ColliderComponent*)> callback)
{
    _exitCallback = std::move(callback);
}

bool ColliderComponent::IsColliding() const
{
    return !_currentColliders.empty();
}
