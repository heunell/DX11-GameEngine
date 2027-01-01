#include "ResourceManager.h"
#include "../Core/PathManager.h"
#include "../Core/Log.h"

bool ResourceManager::Initialize(ID3D11Device* device, PathManager* pathManager)
{
    _pathManager = pathManager;

    std::filesystem::path colorShaderPath    = _pathManager->FindPath(SHADER_PATH) / L"ColorShader.hlsl";
    std::filesystem::path spriteShaderPath   = _pathManager->FindPath(SHADER_PATH) / L"SpriteShader.hlsl";
    std::filesystem::path colliderShaderPath = _pathManager->FindPath(SHADER_PATH) / L"ColliderShader.hlsl";

    // ColliderShader : Position 만 (색은 상수버퍼 b2)
    auto colliderShader = std::make_shared<Shader>();
    if (!colliderShader->LoadVertexShader(device, "ColliderVS", colliderShaderPath.c_str()))
        return false;
    if (!colliderShader->LoadPixelShader(device,  "ColliderPS", colliderShaderPath.c_str()))
        return false;
    colliderShader->AddInputDesc("POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, sizeof(Vector3));
    if (!colliderShader->CreateInputLayout(device))
        return false;
     
    _shaders["ColliderShader"] = colliderShader;

    // ColorShader : Position + Color
    auto colorShader = std::make_shared<Shader>();
    if (!colorShader->LoadVertexShader(device, "ColorVS", colorShaderPath.c_str()))
        return false;
    if (!colorShader->LoadPixelShader(device,  "ColorPS", colorShaderPath.c_str()))
        return false;

    colorShader->AddInputDesc("POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,    sizeof(Vector3));
    colorShader->AddInputDesc("COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT, sizeof(Vector4));
    if (!colorShader->CreateInputLayout(device))
        return false;

    _shaders["ColorShader"] = colorShader;

    // SpriteShader : Position + UV
    auto spriteShader = std::make_shared<Shader>();
    if (!spriteShader->LoadVertexShader(device, "SpriteVS", spriteShaderPath.c_str()))
        return false;
    if (!spriteShader->LoadPixelShader(device,  "SpritePS", spriteShaderPath.c_str()))
        return false;
    spriteShader->AddInputDesc("POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,    sizeof(Vector3));
    spriteShader->AddInputDesc("TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,       sizeof(Vector2));
    if (!spriteShader->CreateInputLayout(device))
        return false;

    _shaders["SpriteShader"] = spriteShader;

    //Quad : 1x1 단위 (크기는 SpriteComponent 의 size, 배율은 Transform의 scale)
    std::vector<VertexColor> quadVertices =
    {
        { { -0.5f,  0.5f, 0.0f }, { 1.0f, 0.0f, 0.0f, 1.0f } },
        { {  0.5f,  0.5f, 0.0f }, { 0.0f, 1.0f, 0.0f, 1.0f } },
        { {  0.5f, -0.5f, 0.0f }, { 0.0f, 0.0f, 1.0f, 1.0f } },
        { { -0.5f, -0.5f, 0.0f }, { 1.0f, 1.0f, 0.0f, 1.0f } }
    };

    std::vector<unsigned int> quadIndices = { 0, 1, 2, 0, 2, 3 };

    auto quadMesh = std::make_shared<Mesh>();
    if (!quadMesh->Initialize(device, quadVertices.data(), sizeof(VertexColor), (unsigned int)quadVertices.size(), quadIndices))
        return false;
    _meshes["Quad"] = quadMesh;
    // SpriteQuad : 같은 모양 + UV ( 좌상단 = UV (0,0), v는 아래로 증가)
    std::vector<VertexUV> spriteVertices =
    {
         { { -0.5f,  0.5f, 0.0f }, { 0.0f, 0.0f } },
         { {  0.5f,  0.5f, 0.0f }, { 1.0f, 0.0f } },
         { {  0.5f, -0.5f, 0.0f }, { 1.0f, 1.0f } },
         { { -0.5f, -0.5f, 0.0f }, { 0.0f, 1.0f } }
    };

    auto spriteQuad = std::make_shared<Mesh>();
    if (!spriteQuad->Initialize(device, spriteVertices.data(), sizeof(VertexUV), (unsigned int)spriteVertices.size(), quadIndices))
        return false;
    _meshes["SpriteQuad"] = spriteQuad;

    // Box2DLine : Collider (LineStrip 0 → 1 → 2 → 3 → 0 으로 닫힌 사각형)
    std::vector<Vector3> lineVertices =
    {
        { -0.5f,  0.5f,  0.0f },
        {  0.5f,  0.5f,  0.0f },
        {  0.5f, -0.5f,  0.0f },
        { -0.5f, -0.5f,  0.0f }
    };
    std::vector<unsigned int> lineIndices = { 0, 1, 2, 3, 0 };

    auto box2DLine = std::make_shared<Mesh>();
    if (!box2DLine->Initialize(device, lineVertices.data(), sizeof(Vector3), (unsigned int)lineVertices.size(), lineIndices, D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP))
        return false;
    _meshes["Box2DLine"] = box2DLine;

    // CircleLine : Collider 반지름 0.5
    std::vector<Vector3>      circleVertices;
    std::vector<unsigned int> circleIndices;
    for (unsigned int i = 0; i < 30; ++i)
    {
        float angle = DegToRad(12.0f * i);
        circleVertices.push_back(Vector3(cosf(angle) * 0.5f, sinf(angle) * 0.5f, 0.0f));
        circleIndices.push_back(i);
    }
    circleIndices.push_back(0);

    auto circleLine = std::make_shared<Mesh>();
    if (!circleLine->Initialize(device, circleVertices.data(), sizeof(Vector3), (unsigned int)circleVertices.size(), circleIndices, D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP))
        return false;
    _meshes["CircleLine"] = circleLine;

    // 픽셀아트는 보간하면 번짐 => POINT + CLAMP
    if (!CreateSampler(device, "PointClamp", D3D11_FILTER_MIN_MAG_MIP_POINT, D3D11_TEXTURE_ADDRESS_CLAMP))
        return false;
    return true;
}

bool ResourceManager::LoadTexture(ID3D11Device* device, const std::string& name, const wchar_t* fileName, const std::string& pathName)
{
    if (_textures.find(name) != (_textures.end()))
        return true; // Load Complete

    std::filesystem::path fullPath = _pathManager->FindPath(pathName) / fileName;
    auto  texture = std::make_shared<Texture>();
    if (!texture->Initialize(device, fullPath.c_str()))
    {
        Log::Error("Texture Load Failed : " + fullPath.string());
        return false;
    }

    _textures[name] = texture;

    return true;
}

bool ResourceManager::CreateAnimSequence2D(const std::string& name, const std::string& textureName)
{
    if (_animSequence2D.find(name) != _animSequence2D.end())
        return true;
    auto sequence = std::make_shared<AnimationSequence2D>();
    if (!sequence->Initialize(GetTexture(textureName)))
        return false;
    _animSequence2D[name] = sequence;
    return true;
}

bool ResourceManager::CreateSampler(ID3D11Device* device, const std::string& name, D3D11_FILTER filter, D3D11_TEXTURE_ADDRESS_MODE addressMode)
{
    if (_samplers.find(name) != _samplers.end())
        return true;
    D3D11_SAMPLER_DESC desc = {};
    desc.Filter             = filter;
    desc.AddressU           = addressMode;
    desc.AddressV           = addressMode;
    desc.AddressW           = addressMode;
    desc.ComparisonFunc     = D3D11_COMPARISON_NEVER;
    desc.MaxLOD             = D3D11_FLOAT32_MAX;

    Microsoft::WRL::ComPtr<ID3D11SamplerState> sampler = nullptr;
    if (FAILED(device->CreateSamplerState(&desc, sampler.GetAddressOf())))
        return false;
    _samplers[name] = sampler;
    return true;
}

void ResourceManager::SetSampler(ID3D11DeviceContext* context, const std::string& name, unsigned int slot) const
{
    auto iterator = _samplers.find(name);
    if (iterator == _samplers.end())
        return;
    context->PSSetSamplers(slot, 1, iterator->second.GetAddressOf());
}

std::shared_ptr<Mesh> ResourceManager::GetMesh(const std::string& name) const
{
    auto iterator = _meshes.find(name);
    return (iterator != _meshes.end()) ? iterator->second : nullptr;
}

std::shared_ptr<Shader> ResourceManager::GetShader(const std::string& name) const
{
    auto iterator = _shaders.find(name);
    return (iterator != _shaders.end()) ? iterator->second : nullptr;
}

std::shared_ptr<Texture> ResourceManager::GetTexture(const std::string& name) const
{
    auto iterator = _textures.find(name);
    return (iterator != _textures.end()) ? iterator->second : nullptr;
}

std::shared_ptr<AnimationSequence2D> ResourceManager::GetAnimSequence2D(const std::string& name) const
{
    auto iterator = _animSequence2D.find(name);
    return (iterator != _animSequence2D.end()) ? iterator->second : nullptr;
}

const std::unordered_map<std::string, std::shared_ptr<Texture>> &ResourceManager::GetTextures() const
{
    return _textures;
}

const std::unordered_map<std::string, std::shared_ptr<AnimationSequence2D>> &ResourceManager::GetAnimSequences2D() const
{
    return _animSequence2D;
}

std::string ResourceManager::GetName(const std::shared_ptr<Mesh> &mesh) const
{
    return FindName(_meshes, mesh);
}

std::string ResourceManager::GetName(const std::shared_ptr<Shader> &shader) const
{
    return FindName(_shaders, shader);
}

std::string ResourceManager::GetName(const std::shared_ptr<Texture> &texture) const
{
    return FindName(_textures, texture);
}

std::string ResourceManager::GetName(const std::shared_ptr<AnimationSequence2D> &sequence) const
{
    return FindName(_animSequence2D, sequence);
}