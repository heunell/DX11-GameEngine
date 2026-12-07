#include "SceneComponent.h"

Transform* SceneComponent::GetTransform()
{
    return &_transform;
}

void SceneComponent::SetParent(SceneComponent* parent)
{
    _parent = parent;
}

Matrix SceneComponent::GetWorldMatrix() const
{
    Matrix local = _transform.GetLocalMatrix();
    return _parent ? local * _parent->GetWorldMatrix() : local; // 자식 * 부모 순서 (행벡터 규약)
}
