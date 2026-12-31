#include "PathManager.h"

bool PathManager::Initialize()
{
    wchar_t exePath[MAX_PATH] = {};
    if (GetModuleFileNameW(nullptr, exePath, MAX_PATH) == 0)
        return false;

    _rootPath = std::filesystem::path(exePath).parent_path().parent_path();

    AddPath(SHADER_PATH,  L"Resources/Shader");
    AddPath(TEXTURE_PATH, L"Resources/Texture");
    AddPath(TABLE_PATH,   L"Resources/Table");
    AddPath(SCENE_PATH,   L"Resources/Scene");
    return true;
}

void PathManager::AddPath(const std::string& pathName, const std::filesystem::path& path)
{
    _paths[pathName] = _rootPath / path;
}

std::filesystem::path PathManager::FindPath(const std::string& pathName) const
{
    auto iterator = _paths.find(pathName);
    if (iterator == _paths.end())
        return {};
    return iterator->second;
}
