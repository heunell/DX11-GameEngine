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
    Matrix world = GetWorldMatrix();
    float  scale = fmaxf(Vector2(world._11, world._12).Length(), Vector2(world._21, world._22).Length());
    Matrix matrix;
    matrix.Scaling(Vector2(_radius * 2.0f * scale, _radius * 2.0f * scale));
    matrix._41 = world._41;
    matrix._42 = world._42;
    matrix._43 = world._43;
    return matrix;
}

float ColliderCircle::GetRadius() const
{
    return _radius;
}

const char* ColliderCircle::GetTypeName() const
{
    return "Circle";
}

void ColliderCircle::Save(std::ostream& file, Engine* engine) const
{
    ColliderComponent::Save(file, engine);
    file << "Radius " << _radius << '\n';
}

void ColliderCircle::Load(const std::string& key, std::istream& line, Engine* engine)
{
    if(key == "Radius")
        line >> _radius;
    else
        ColliderComponent::Load(key, line, engine);
}