#include "ColliderCircle.h"
#include "ColliderBox2D.h"
#include "../Collision/Collision.h"

void ColliderCircle::SetRadius(float radius)
{
    _radius = radius;
}

CircleInfo ColliderCircle::GetInfo() const
{
    Matrix     matrix = GetRenderMatrix();
    CircleInfo info;
    info.Center = Vector2(matrix._41, matrix._42);
    info.Radius = Vector2(matrix._11, matrix._12).Length() * 0.5f; // Mesh 반지름 0.5
    return info;
}

bool ColliderCircle::Collide(ColliderComponent* other)
{
    auto* circle = dynamic_cast<ColliderCircle*>(other);
    if (circle)
        return Collision::CircleToCircle(GetInfo(), circle->GetInfo());
    auto* box = dynamic_cast<ColliderBox2D*>(other);
    if (box)
        return Collision::Box2DToCircle(box->GetInfo(), GetInfo());
    return false;
}

Matrix ColliderCircle::GetRenderMatrix() const
{
    Matrix size;
    size.Scaling(Vector2(_radius * 2.0f, _radius * 2.0f)); // 지름 (메시가 반지름 0.5)
    return size * GetWorldMatrix();
}

float ColliderCircle::GetRadius() const
{
    return _radius;
}
