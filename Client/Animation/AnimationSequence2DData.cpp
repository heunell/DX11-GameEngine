#include "AnimationSequence2DData.h"

bool AnimationSequence2DData::Initialize(std::shared_ptr<AnimationSequence2D> sequence, bool isLoop, float playTime, float playScale, bool isReverse)
{
    if (!sequence || sequence->GetFrameCount() == 0)
        return false;
    _sequence  = sequence;
    _isLoop    = isLoop;
    _playTime  = playTime;
    _playScale = playScale;
    _isReverse = isReverse;
    Reset();
    return true;
}

void AnimationSequence2DData::Update(float deltaTime)
{
    int   frameCount = _sequence->GetFrameCount();
    float frameTime  = _playTime / frameCount; // 프레임이 추가될 수 있으니 매번 계산
    _time += deltaTime * _playScale;
    if (_time < frameTime)
        return;
    _time -= frameTime;
    _frame += _isReverse ? -1 : 1;
    if (_frame < 0 || _frame >= frameCount)
    {
        if (_isLoop)
            _frame = _isReverse ? frameCount - 1 : 0;
        else
            _frame = _isReverse ? 0 : frameCount - 1;
    }
}

void AnimationSequence2DData::Reset()
{
    _frame = _isReverse ? _sequence->GetFrameCount() - 1 : 0;
    _time = 0.0f;
}

std::shared_ptr<AnimationSequence2D> AnimationSequence2DData::GetSequence() const
{
    return _sequence;
}

int AnimationSequence2DData::GetFrame() const
{
    return _frame;
}
