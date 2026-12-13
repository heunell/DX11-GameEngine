#include "Scene.h"
#include "../Component/ColliderComponent.h"

void Scene::CheckCollision()
{
    std::vector<ColliderComponent*> colliders;
    for (const auto& object : _objects)
    {
        for (const auto& component : object->GetComponents())
        {
            auto* collider = dynamic_cast<ColliderComponent*>(component.get());
            if (!collider)
                continue;
            collider->SetColliding(false); // 이번 프레임 판정 전에 초기화
            colliders.push_back(collider);
        }
    }
    for (size_t i = 0; i < colliders.size(); ++i)
    {
        for (size_t j = i + 1; j < colliders.size(); ++j)
        {
            if (!colliders[i]->Collide(colliders[j]))
                continue;
            colliders[i]->SetColliding(true);
            colliders[j]->SetColliding(true);
        }
    }
}

bool Scene::Initialize(unsigned int width, unsigned int height)
{
    _cameraManager = std::make_unique<CameraManager>();
    return _cameraManager->Initialize(width, height);
}

void Scene::Update(float deltaTime)
{
    if (_sceneMode)
        _sceneMode->Update(deltaTime);
    for (auto& object : _objects)
        object->Update(deltaTime);
    std::erase_if(_objects, [](const std::unique_ptr<GameObject>& object)
        {
            return !object->IsActive();
        });
    CheckCollision();
}

CameraManager* Scene::GetCameraManager() const
{
    return _cameraManager.get();
}

const std::vector<std::unique_ptr<GameObject>>& Scene::GetObjects() const
{
    return _objects;
}
