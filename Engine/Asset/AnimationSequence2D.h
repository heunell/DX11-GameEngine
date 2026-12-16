#pragma once
#include "Texture.h"

class AnimationSequence2D 
{
public:
	AnimationSequence2D()  = default;
	~AnimationSequence2D() = default;
	AnimationSequence2D(const AnimationSequence2D&)              = delete;
	AnimationSequence2D(AnimationSequence2D&&)                   = delete;
	AnimationSequence2D& operator = (const AnimationSequence2D&) = delete;
	AnimationSequence2D& operator = (AnimationSequence2D&&)      = delete;

private:
	std::shared_ptr<Texture>		_texture = nullptr;
	std::vector<AnimationFrameData> _frames;

public:
	bool Initialize(std::shared_ptr<Texture> texture);
	void AddFrame(const Vector2& start, const Vector2& size);
	std::shared_ptr<Texture> GetTexture() const;
	const AnimationFrameData& GetFrameData(int index) const;
	int GetFrameCount() const;
};