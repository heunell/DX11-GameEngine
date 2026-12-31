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
    if (_isEnd)
        return;

    int   frameCount = _sequence->GetFrameCount();
    float frameTime  = _playTime / frameCount; // 프레임이 추가될 수 있으니 매번 계산
    _time += deltaTime * _playScale;
    if (_time >= frameTime)
    {
        _time -= frameTime;
        _frame += _isReverse ? -1 : 1;
        
        if (_frame < 0 || _frame >= frameCount)
        {
            if (_isLoop)
            {
                _frame = _isReverse ? frameCount - 1 : 0;
                for (auto& notify : _notifies)
                    notify.IsCalled = false;
            }
            else
            {
                _frame = _isReverse ? 0 : frameCount -1;
                _isEnd = true;
            }
            if (_endCallBack)
                _endCallBack();
        }
    }
    for (auto& notify : _notifies)
    {
        if (!notify.IsCalled && notify.Frame == _frame)
        {
            notify.IsCalled = true;
            notify.CallBack();
        }
    }
}

void AnimationSequence2DData::Reset()
{
    _frame = _isReverse ? _sequence->GetFrameCount() - 1 : 0;
    _time = 0.0f;
    _isEnd = false;
    for (auto& notify : _notifies)
        notify.IsCalled = false;
}

std::shared_ptr<AnimationSequence2D> AnimationSequence2DData::GetSequence() const
{
    return _sequence;
}

int AnimationSequence2DData::GetFrame() const
{
    return _frame;
}

float AnimationSequence2DData::GetPlayTime() const
{
    return _playTime;
}

float AnimationSequence2DData::GetPlayScale() const
{
    return _playScale;
}

bool AnimationSequence2DData::IsLoop() const
{
    return _isLoop;
}

bool AnimationSequence2DData::IsReverse() const
{
    return _isReverse;
}

void AnimationSequence2DData::AddNotify(int frame, std::function<void()> callBack)
{
    Animation2DNotify notify;
    notify.Frame    = frame;
    notify.CallBack = callBack;
    _notifies.push_back(notify);
}

void AnimationSequence2DData::SetEndCallBack(std::function<void()> callBack)
{
    _endCallBack = callBack;
}
