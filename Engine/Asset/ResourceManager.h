#pragma once
#include "../Core/GameInfo.h"
#include "../Shader/Shader.h"
#include "Mesh.h"
#include "Texture.h"
#include "AnimationSequence2D.h"
#include "wrl.h"

class PathManager;

class ResourceManager
{
public:
    ResourceManager()  = default;
    ~ResourceManager() = default;
    ResourceManager(const ResourceManager&)              = delete;
    ResourceManager(ResourceManager&&)                   = delete;
    ResourceManager& operator = (const ResourceManager&) = delete;
    ResourceManager& operator = (ResourceManager&&)      = delete;

private:
    PathManager* _pathManager = nullptr;

private:
    std::unordered_map<std::string, std::shared_ptr<Mesh>>                      _meshes;
    std::unordered_map<std::string, std::shared_ptr<Shader>>                    _shaders;
    std::unordered_map<std::string, std::shared_ptr<Texture>>                   _textures;
    std::unordered_map<std::string, std::shared_ptr<AnimationSequence2D>>       _animSequence2D;
    std::unordered_map<std::string, Microsoft::WRL::ComPtr<ID3D11SamplerState>> _samplers;

public:
    bool Initialize(ID3D11Device* device, PathManager* pathManager);
    bool LoadTexture(ID3D11Device* device, const std::string& name, const wchar_t* fileName, const std::string& pathName = TEXTURE_PATH);
    bool CreateAnimSequence2D(const std::string& name, const std::string& textureName);
    bool CreateSampler(ID3D11Device* device, const std::string& name, D3D11_FILTER filter, D3D11_TEXTURE_ADDRESS_MODE addressMode);
    void SetSampler(ID3D11DeviceContext* context, const std::string& name, unsigned int slot) const;

    std::shared_ptr<Mesh>                GetMesh(const std::string& name)           const;
    std::shared_ptr<Shader>              GetShader(const std::string& name)         const;
    std::shared_ptr<Texture>             GetTexture(const std::string& name)        const;
    std::shared_ptr<AnimationSequence2D> GetAnimSequence2D(const std::string& name) const;

    const std::unordered_map<std::string, std::shared_ptr<Texture>>&             GetTextures()        const;
    const std::unordered_map<std::string, std::shared_ptr<AnimationSequence2D>>& GetAnimSequences2D() const;

    std::string GetName(const std::shared_ptr<Mesh>& mesh)                    const;
    std::string GetName(const std::shared_ptr<Shader>& shader)                const;
    std::string GetName(const std::shared_ptr<Texture>& texture)              const;
    std::string GetName(const std::shared_ptr<AnimationSequence2D>& sequence) const;

private:
    template<typename T>
    std::string FindName(const std::unordered_map<std::string, std::shared_ptr<T>>& resources, const std::shared_ptr<T>& resource) const
    {
        for(const auto& [name, value] : resources)
            if(value == resource)
                return name;
        return "";
    }
};