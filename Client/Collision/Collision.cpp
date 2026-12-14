#include "Collision.h"

bool Collision::Box2DToBox2D(const Box2DInfo& src, const Box2DInfo& dest)
{
    Vector2 centerDir = dest.Center - src.Center;
    Vector2 axes[4]   = { src.Axis[0], src.Axis[1], dest.Axis[0], dest.Axis[1] };
    for (const Vector2& axis : axes)
    {
        float centerDistance = fabsf(centerDir.Dot(axis));
        float srcRadius      = fabsf(src.Axis[0].Dot(axis))  * src.Length.x  + fabsf(src.Axis[1].Dot(axis))  * src.Length.y;
        float destRadius     = fabsf(dest.Axis[0].Dot(axis)) * dest.Length.x + fabsf(dest.Axis[1].Dot(axis)) * dest.Length.y;
        if (centerDistance > srcRadius + destRadius)
            return false;
    }
    return true;
}

bool Collision::CircleToCircle(const CircleInfo& src, const CircleInfo& dest)
{
    return src.Center.Distance(dest.Center) <= src.Radius + dest.Radius; // 중심거리 <= 반지름 합
}

bool Collision::Box2DToCircle(const Box2DInfo& box, const CircleInfo& circle)
{
    return false;
}
