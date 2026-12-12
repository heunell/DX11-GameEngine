#include "Scene.h"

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
}

CameraManager* Scene::GetCameraManager() const
{
    return _cameraManager.get();
}

const std::vector<std::unique_ptr<GameObject>>& Scene::GetObjects() const
{
    return _objects;
}
