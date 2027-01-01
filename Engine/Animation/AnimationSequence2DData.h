#pragma once
#include "../Asset/AnimationSequence2D.h"

struct Animation2DNotify
{
	int  Frame	  = 0;
	bool IsCalled = false;
	std::function<void()> CallBack;
};

class AnimationSequence2DData
{
public:
	AnimationSequence2DData()  = default;
	~AnimationSequence2DData() = default;
	AnimationSequence2DData(const AnimationSequence2DData&)              = delete;
	AnimationSequence2DData(AnimationSequence2DData&&)		             = delete;
	AnimationSequence2DData& operator = (const AnimationSequence2DData&) = delete;
	AnimationSequence2DData& operator = (AnimationSequence2DData&&)		 = delete;

private:
	std::shared_ptr<AnimationSequence2D> _sequence    = nullptr;
	std::function<void()>		         _endCallBack;
	std::vector<Animation2DNotify>       _notifies;
	int   _frame     = 0;		// 현재 프레임
	float _time      = 0.0f;	// 현재 프레임에서 지난 시간
	float _playTime  = 1.0f;	// 한 바퀴 재생 시간
	float _playScale = 1.0f;	// 재생 배속
	bool  _isLoop    = false;
	bool  _isReverse = false;
	bool  _isEnd     = false;

public:
	bool Initialize(std::shared_ptr<AnimationSequence2D> sequence, bool isLoop, float playTime, float playScale, bool isReverse);
	void Update(float deltaTime);
	void Reset();

	std::shared_ptr<AnimationSequence2D> GetSequence()  const;
	int									 GetFrame()	    const;
	float								 GetPlayTime()  const;
	float                                GetPlayScale() const;
	bool                                 IsLoop()       const;
	bool                                 IsReverse()    const;
	void AddNotify(int frame, std::function<void()> callBack);
	void SetEndCallBack(std::function<void()> callBack);
};