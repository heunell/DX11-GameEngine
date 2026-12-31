#include "ColliderComponent.h"
#include "../Core/Engine.h"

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

void ColliderComponent::SetProfile(CollisionProfile* profile)
{
    _profile = profile;
}

bool ColliderComponent::IsColliding() const
{
    return !_currentColliders.empty();
}

bool ColliderComponent::CanCollide(const ColliderComponent* other) const
{
    if (!_profile || !other->_profile)
        return true; // profile 이 없다면 모두 충돌
    bool thisToOther = (_profile->CollisionMask & (1u << other->_profile->Channel)) != 0;
    bool otherToThis = (other->_profile->CollisionMask & (1u << _profile->Channel)) != 0;
    return thisToOther && otherToThis; // 한쪽이라도 무시한다면 무시하게 (unreal 방식)
}

const CollisionProfile* ColliderComponent::GetProfile() const
{
    return _profile;
}

void ColliderComponent::Save(std::ostream &file, Engine *engine) const
{
    SceneComponent::Save(file, engine);
    if(_profile)
        file << "Profile " << std::quoted(_profile->Name) << '\n';
}

void ColliderComponent::Load(const std::string &key, std::istream &line, Engine *engine)
{
    if(key == "Profile")
    {
        std::string name;
        line >> std::quoted(name);
        SetProfile(engine->GetCollisionManager()->FindProfile(name));
    }
    else
        SceneComponent::Load(key, line, engine);
}
