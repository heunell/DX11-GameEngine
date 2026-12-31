#include "AnimationSequence2DInstance.h"

bool AnimationSequence2DInstance::AddAnimation(std::shared_ptr<AnimationSequence2D> sequence, const std::string& name, bool isLoop, float playTime, float playScale, bool isReverse)
{
    if (GetAnimation(name))
        return true;

    auto animation = std::make_unique<AnimationSequence2DData>();
    if (!animation->Initialize(sequence, isLoop, playTime, playScale, isReverse))
        return false;

    if (!_currentAnimation)
        _currentAnimation = animation.get();

    _animations[name] = std::move(animation);\

    return true;
}

void AnimationSequence2DInstance::ChangeAnimation(const std::string& name)
{
    AnimationSequence2DData* animation = GetAnimation(name);
    if (!animation || animation == _currentAnimation)
        return;

    _currentAnimation = animation;
    _currentAnimation->Reset();
}

void AnimationSequence2DInstance::Update(float deltaTime)
{
    if (_currentAnimation)
        _currentAnimation->Update(deltaTime);
}

AnimationSequence2DData* AnimationSequence2DInstance::GetAnimation(const std::string& name) const
{
    auto iterator = _animations.find(name);
    return (iterator != _animations.end()) ? iterator->second.get() : nullptr;
}

AnimationSequence2DData* AnimationSequence2DInstance::GetCurrentAnimation() const
{
    return _currentAnimation;
}

const std::map<std::string, std::unique_ptr<AnimationSequence2DData>> &AnimationSequence2DInstance::GetAnimations() const
{
    return _animations;
}
