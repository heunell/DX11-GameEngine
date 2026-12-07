#pragma once
#include <DirectXMath.h>
#include <DirectXPackedVector.h>
#include <string>
#include <assert.h>

#include "../Core/Flag.h"

using namespace DirectX;

#define PI 3.141592f

static float DegToRad(float angle)
{
	return angle / 180.0f * PI;
}

static float RadToDeg(float angle)
{
	return angle * 180.0f / PI;
}