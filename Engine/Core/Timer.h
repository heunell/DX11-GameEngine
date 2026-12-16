#pragma once
#include "GameInfo.h"

class Timer
{
public:
	Timer() = default;
	~Timer() = default;

private:
	LARGE_INTEGER _frequency = {};
	LARGE_INTEGER _prevTime  = {};
	float		  _deltaTime = 0.0f;

public:
	void  Initialize();
	void  Update();
	float GetDeltaTime() const { return _deltaTime; }
};

