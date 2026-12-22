#include "SceneManager.h"

bool SceneManager::ChangeScene()
{
    if (!_nextScene)
        return false;
    _scene = std::move(_nextScene);
    return true;
}

bool SceneManager::Initialize(unsigned int width, unsigned int height)
{
    _width  = width;
    _height = height;
    _scene  = std::make_unique<Scene>();
    return _scene->Initialize(width, height);
}

bool SceneManager::Update(float deltaTime)
{
    _scene->Update(deltaTime);
    return ChangeScene();
}

bool SceneManager::RestartScene()
{
    if (!_restart)
        return false;
    return _restart();
}

Scene* SceneManager::GetScene() const
{
    return _scene.get();
}
