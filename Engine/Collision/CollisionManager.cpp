#include "CollisionManager.h"
#include "../Common/CSVParser.h"
#include "../Core/Log.h"

bool CollisionManager::LoadProfile(const std::filesystem::path& filePath)
{
    CSVParser parser;
    if(!parser.Load(filePath))
    {
        Log::Error("Collision Profile File Load Failed : " + filePath.string());
        return false;
    }

    // 머리글 : Profile, Channel, ChannelName1, ChannelName2, ChannelName3, ... (열 순서 = 채널 번호)
    const std::vector<std::string>& labels = parser.GetLabels();
    for(size_t i = 2; i < labels.size(); ++i)
        if(!CreateChannel(labels[i]))
        {
            Log::Error("Collision Channel Create Failed (duplicate or over 32) : " + labels[i]);
            return false;
        }

    // 행(row) : 프로필 이름, 속한 채널, 채널별 Collision / Ignore
    for(const std::vector<std::string>& row : parser.GetRows())
    {
        if(row.size() != labels.size())
        {
            Log::Error("Collision Profile Column Count Mismatch : " + row[0]);
            return false; // 칸 수가 머리글과 다름
        }
        if(!CreateProfile(row[0], row[1]))
        {
            Log::Error("Collision Profile Create Failed(duplicate name or unknown channel) : " + row[0]);
            return false;
        }
        for(size_t i = 2; i < row.size(); ++i)
        {
            if(row[i] != "Collision" && row[i] != "Ignore")
            {
                Log::Error("Collision State must be Collision or Ignore : " + row[0] + " / " + labels[i] + " = " + row[i]);
                return false; // 오타 예방
            }
            SetCollisionState(row[0], labels[i], row[i] == "Collision");
        }
    }
    return true;
}

bool CollisionManager::CreateChannel(const std::string& name)
{
    if (FindChannel(name) != -1)
        return false; // 이름 중복
    if (_channels.size() >= 32)
        return false; // unsigned int 비트 수 = 채널 최대 32
    _channels.push_back(name);
    return true;
}

bool CollisionManager::CreateProfile(const std::string& name, const std::string& channelName)
{
    if (_profiles.find(name) != _profiles.end())
        return false; // 이름 중복
    int channel = FindChannel(channelName);
    if (channel == -1)
        return false; // 없는 채널
    CollisionProfile profile;
    profile.Name = name;
    profile.Channel = (unsigned int)channel;
    _profiles[name] = profile;
    return true;
}

bool CollisionManager::SetCollisionState(const std::string& profileName, const std::string& channelName, bool collision)
{
    CollisionProfile* profile = FindProfile(profileName);
    int channel = FindChannel(channelName);
    if (!profile || channel == -1)
        return false;
    if (collision)
        profile->CollisionMask |= (1u << channel); // 비트 켜기
    else
        profile->CollisionMask &= ~(1u << channel); // 비트 끄기
    return true;
}

int CollisionManager::FindChannel(const std::string& name) const
{
    auto iterator = std::find(_channels.begin(), _channels.end(), name);
    if (iterator == _channels.end())
        return -1;
    return (int)(iterator - _channels.begin()); // 목록 안 위치 = 채널 번호
}

CollisionProfile* CollisionManager::FindProfile(const std::string& name)
{
    auto iterator = _profiles.find(name);
    if (iterator == _profiles.end())
    {
        Log::Warning("Collision Profile Not Found : " + name);
        return nullptr;
    }
    return &iterator->second;
}

const std::unordered_map<std::string, CollisionProfile>& CollisionManager::GetProfiles() const
{
    return _profiles;
}
