#pragma once
#include "../Core/GameInfo.h"

class Collision
{
public:
	static bool Box2DToBox2D(const Box2DInfo& src, const Box2DInfo& dest);
	static bool CircleToCircle(const CircleInfo& src, const CircleInfo& dest);
	static bool Box2DToCircle(const Box2DInfo& box, const CircleInfo& circle);
};

