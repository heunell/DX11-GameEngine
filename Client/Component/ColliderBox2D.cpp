#include "ColliderBox2D.h"

void ColliderBox2D::SetSize(float width, float height)
{
    _size = Vector2(width, height);
}

Matrix ColliderBox2D::GetRenderMatrix() const
{
    Matrix size;
    size.Scaling(_size);
    return size * GetWorldMatrix();
}
