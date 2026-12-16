#pragma once
#include "GameInfo.h"
#include <filesystem>

class PathManager
{
public:
	PathManager()  = default;
	~PathManager() = default;
	PathManager(const PathManager&)              = delete;
	PathManager(PathManager&&)                   = delete;
	PathManager& operator = (const PathManager&) = delete;
	PathManager& operator = (PathManager&&)      = delete;

private:
	std::filesystem::path _rootPath; // Bin , Resources
	std::unordered_map<std::string, std::filesystem::path> _paths;

public:
	bool Initialize();
	void AddPath(const std::string& pathName, const std::filesystem::path& path);
	std::filesystem::path FindPath(const std::string& pathName) const;
};

