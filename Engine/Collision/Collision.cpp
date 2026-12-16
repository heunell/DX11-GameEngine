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
    // 원 중심을 Box2D 기준 좌표로 (Box2D 중심 = 원점, Box2D 축 = x, y)
    Vector2 centerDir = circle.Center - box.Center;
    float localX = centerDir.Dot(box.Axis[0]);
    float localY = centerDir.Dot(box.Axis[1]);

    // Box2D 범위로 잘라내면 = Box2D 안에서 Circle 중심과 가장 가까운 점
    float closestX = std::clamp(localX, -box.Length.x, box.Length.x);
    float closestY = std::clamp(localY, -box.Length.y, box.Length.y);

    // 가장 가까운 점까지 거리 <= 반지름
    return Vector2(localX - closestX, localY - closestY).Length() <= circle.Radius;
}
