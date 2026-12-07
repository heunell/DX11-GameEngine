#include "AnimationSequence2D.h"

bool AnimationSequence2D::Initialize(std::shared_ptr<Texture> texture)
{
    if (!texture)
        return false;
    _texture = texture;
    return true;
}

void AnimationSequence2D::AddFrame(const Vector2& start, const Vector2& size)
{
    AnimationFrameData frame;
    frame.Start = start;
    frame.Size  = size;
    _frames.push_back(frame);
}

std::shared_ptr<Texture> AnimationSequence2D::GetTexture() const
{
    return _texture;
}

const AnimationFrameData& AnimationSequence2D::GetFrameData(int index) const
{
    return _frames[index];
}

int AnimationSequence2D::GetFrameCount() const
{
    return (int)_frames.size();
}
