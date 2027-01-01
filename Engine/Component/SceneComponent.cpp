#include "SceneComponent.h"
#include "../Object/GameObject.h"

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

const char* SceneComponent::GetTypeName() const
{
    return "Scene";
}

void SceneComponent::Save(std::ostream& file, Engine* engine) const
{
    const Vector3& position = _transform.GetPosition();
    const Vector3& rotation = _transform.GetRotation();
    const Vector3& scale    = _transform.GetScale();

    file << "Position " << position.x << ' ' << position.y << ' ' << position.z << '\n';
    file << "Rotation " << rotation.x << ' ' << rotation.y << ' ' << rotation.z << '\n';
    file << "Scale "    << scale.x    << ' ' << scale.y    << ' ' << scale.z    << '\n';   
    file << "Layer "    << std::quoted(_layerName) << '\n'; 

    const auto& components = _owner->GetComponents();
    for(size_t i = 0; i < components.size(); ++i)
        if(_parent && components[i].get() == _parent)
            file << "Parent " << i << '\n';
}

void SceneComponent::Load(const std::string& key, std::istream& line, Engine* engine)
{
    Vector3 value;
    if(key == "Position")
    {
        line >> value.x >> value.y >> value.z;
        _transform.SetPosition(value.x, value.y, value.z);
    }
    else if(key == "Rotation")
    {
        line >> value.x >> value.y >> value.z;
        _transform.SetRotation(value.x, value.y, value.z);
    }
    else if(key == "Scale")
    {
        line >> value.x >> value.y >> value.z;
        _transform.SetScale(value.x, value.y, value.z);
    }
    else if(key == "Layer")
        line >> std::quoted(_layerName);
    else if(key == "Parent")
    {
        size_t index = 0;
        line >> index;
        const auto& components = _owner->GetComponents();
        if(index < components.size())
            SetParent(dynamic_cast<SceneComponent*>(components[index].get()));
    }
}

Matrix SceneComponent::GetWorldMatrix() const
{
    Matrix local = _transform.GetLocalMatrix();
    return _parent ? local * _parent->GetWorldMatrix() : local; // 자식 * 부모 순서 (행벡터 규약)
}
