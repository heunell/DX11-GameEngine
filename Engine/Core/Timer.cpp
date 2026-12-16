#include "Timer.h"

void Timer::Initialize()
{
	QueryPerformanceFrequency(&_frequency);
	QueryPerformanceCounter(&_prevTime);
}

void Timer::Update()
{
	LARGE_INTEGER currentTime;
	QueryPerformanceCounter(&currentTime);
	double dt  = static_cast<double>(currentTime.QuadPart - _prevTime.QuadPart) / static_cast<double >(_frequency.QuadPart);
	_deltaTime = static_cast<float>(dt);
	_prevTime  = currentTime;
	if (_deltaTime > 0.1f)
		_deltaTime = 0.1f;
}
