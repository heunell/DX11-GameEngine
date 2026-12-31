#pragma once
#include "AnimationSequence2DData.h"
class AnimationSequence2DInstance
{
public:
	AnimationSequence2DInstance()  = default;
	~AnimationSequence2DInstance() = default;
	AnimationSequence2DInstance(const AnimationSequence2DInstance&)				 = delete;
	AnimationSequence2DInstance(AnimationSequence2DInstance&&)					 = delete;
	AnimationSequence2DInstance& operator = (const AnimationSequence2DInstance&) = delete;
	AnimationSequence2DInstance& operator = (AnimationSequence2DInstance&&)		 = delete;

private:
	std::map<std::string, std::unique_ptr< AnimationSequence2DData>> _animations;
	AnimationSequence2DData* _currentAnimation = nullptr;

public:
	bool AddAnimation(std::shared_ptr<AnimationSequence2D> sequence, const std::string& name, bool isLoop = true, float playTime = 1.0f, float playScale = 1.0f, bool isReverse = false);
	void ChangeAnimation(const std::string& name);
	void Update(float deltaTime);

	AnimationSequence2DData* GetAnimation(const std::string& name) const;
	AnimationSequence2DData* GetCurrentAnimation() const;

	const std::map<std::string, std::unique_ptr<AnimationSequence2DData>>& GetAnimations() const;
};

