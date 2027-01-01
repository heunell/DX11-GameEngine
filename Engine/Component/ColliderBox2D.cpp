#include "ColliderBox2D.h"
#include "ColliderCircle.h"
#include "../Collision/Collision.h"

void ColliderBox2D::SetSize(float width, float height)
{
    _size = Vector2(width, height);
}

Box2DInfo ColliderBox2D::GetInfo() const
{
    Matrix matrix = GetRenderMatrix();

    Box2DInfo info;
    info.Center  = Vector2(matrix._41, matrix._42); // 이동 = 중심
    info.Axis[0] = Vector2(matrix._11, matrix._12); // 1x1의 x변이 늘어나고 돌아간 결과
    info.Axis[1] = Vector2(matrix._21, matrix._22);
    info.Length  = Vector2(info.Axis[0].Length() * 0.5f, info.Axis[1].Length() * 0.5f); // 1x1의 반 = 0.5
    info.Axis[0].Normalize();
    info.Axis[1].Normalize();
    return info;
}

bool ColliderBox2D::Collide(ColliderComponent* other)
{
    auto* box = dynamic_cast<ColliderBox2D*>(other);
    if (box)
        return Collision::Box2DToBox2D(GetInfo(), box->GetInfo());
    auto* circle = dynamic_cast<ColliderCircle*>(other);
    if (circle)
        return Collision::Box2DToCircle(GetInfo(), circle->GetInfo());
    return false;
}

Matrix ColliderBox2D::GetRenderMatrix() const
{
    Matrix size;
    size.Scaling(_size);
    return size * GetWorldMatrix();
}

const Vector2& ColliderBox2D::GetSize() const
{
    return _size;
}

const char* ColliderBox2D::GetTypeName() const
{
    return "Box2D";
}

void ColliderBox2D::Save(std::ostream &file, Engine *engine) const
{
    ColliderComponent::Save(file, engine);
    file << "Size " << _size.x << ' ' << _size.y << '\n';
}

void ColliderBox2D::Load(const std::string &key, std::istream &line, Engine *engine)
{
    if(key == "Size")
        line >> _size.x >> _size.y;
    else
        ColliderComponent::Load(key, line, engine);
}
