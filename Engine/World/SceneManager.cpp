#include "SceneManager.h"
#include "../Core/Log.h"
bool SceneManager::ChangeScene()
{
    if (!_nextScene)
        return false;
    _scene = std::move(_nextScene);
    return true;
}

std::string SceneManager::GetText() const
{
    return _isKeep ? _keepText : _scene->Save(_engine);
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


bool SceneManager::OpenScene(const std::filesystem::path& scenePath)
{
    std::string text;
    std::ifstream file(scenePath);
    if(file)
        text.assign(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
    else if(!scenePath.empty())
        Log::Warning("Scene File Not Found : " + scenePath.string());
    
    if(!_createScene(text))
        return false;
    _scenePath = scenePath;
    _savedText = _nextScene->Save(_engine);
    return true;
}

bool SceneManager::SaveScene(const std::filesystem::path& scenePath)
{
    if(scenePath.empty())
        return false;
    
    std::string text = GetText();
    std::filesystem::create_directories(scenePath.parent_path());
    std::ofstream file(scenePath);
    file << text;
    file.close();
    if(!file)
        return false;
    _scenePath = scenePath;
    _savedText = text;
    return true;
}

void SceneManager::KeepScene()
{
    _keepText = _scene->Save(_engine);
    _isKeep   = true;
}

bool SceneManager::ReturnScene()
{
    _isKeep = false;
    return _createScene(_keepText);
}

bool SceneManager::IsSaved() const
{
    return GetText() == _savedText;
}

Scene* SceneManager::GetScene() const
{
    return _scene.get();
}

const std::filesystem::path& SceneManager::GetScenePath() const
{
    return _scenePath;
}