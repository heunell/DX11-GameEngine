#pragma once
#include "../Core/GameInfo.h"
#include <filesystem>

class CollisionManager
{
public:
	CollisionManager()  = default;
	~CollisionManager() = default;
	CollisionManager(const CollisionManager&) = delete;
	CollisionManager(CollisionManager&&) = delete;
	CollisionManager& operator = (const CollisionManager&) = delete;
	CollisionManager& operator = (CollisionManager&&) = delete;

private:
	std::vector<std::string>						  _channels; // 번호 = 위치
	std::unordered_map<std::string, CollisionProfile> _profiles;

public:
    bool LoadProfile(const std::filesystem::path& filePath);
	bool CreateChannel(const std::string& name);
	bool CreateProfile(const std::string& name, const std::string& channelName);
	bool SetCollisionState(const std::string& profileName, const std::string& channelName, bool collision);
	int  FindChannel(const std::string& name) const; // 없으면 -1
	CollisionProfile* FindProfile(const std::string& name);
	const std::unordered_map<std::string, CollisionProfile>& GetProfiles() const;
};
