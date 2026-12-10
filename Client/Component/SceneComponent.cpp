#include "SceneComponent.h"

Transform* SceneComponent::GetTransform()
{
    return &_transform;
}

void SceneComponent::SetParent(SceneComponent* parent)
{
    _parent = parent;
}

void SceneComponent::SetLayerName(const std::string& layerName)
{
    _layerName = layerName;
}

const std::string& SceneComponent::GetLayerName() const
{
    return _layerName;
}

Matrix SceneComponent::GetWorldMatrix() const
{
    Matrix local = _transform.GetLocalMatrix();
    return _parent ? local * _parent->GetWorldMatrix() : local; // 자식 * 부모 순서 (행벡터 규약)
}
