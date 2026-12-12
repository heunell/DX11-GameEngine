#include "SceneManager.h"

bool SceneManager::Initialize(unsigned int width, unsigned int height)
{
    _scene = std::make_unique<Scene>();
    return _scene->Initialize(width, height);
}

void SceneManager::Update(float deltaTime)
{
    _scene->Update(deltaTime);
}

Scene* SceneManager::GetScene() const
{
    return _scene.get();
}
