#pragma once
#include "../Core/GameInfo.h"
#include "../Shader/ConstantBuffer.h"
#include "../Object/GameObject.h"
#include "../Component/CameraComponent.h"
#include "RenderStateManager.h"

class Mesh;
class Shader;
class ResourceManager;
class SpriteComponent;

struct RenderLayer
{
    std::string                   Name;
    std::vector<SpriteComponent*> RenderList;
    int                           Priority    = 0;
    bool                          SortY       = false;
};

class RenderManager
{
public:
    RenderManager()  = default;
    ~RenderManager() = default;
    RenderManager(const RenderManager&)              = delete;
    RenderManager(RenderManager&&)                   = delete;
    RenderManager& operator = (const RenderManager&) = delete;
    RenderManager& operator = (RenderManager&&)      = delete;

private:
    std::unique_ptr<ConstantBuffer>     _transformBuffer    = nullptr;
    std::unique_ptr<ConstantBuffer>     _animation2DBuffer  = nullptr;
    std::unique_ptr<RenderStateManager> _renderStateManager = nullptr;
    std::shared_ptr<RenderState>        _alphaBlendState    = nullptr; // 매 프레임 이름 검색을 피하려고 캐시
    std::unique_ptr<ConstantBuffer>     _colliderBuffer     = nullptr;
    std::shared_ptr<Mesh>               _box2DLineMesh      = nullptr; // 모든 충돌체가 같은 메시/셰이더라 캐시
    std::shared_ptr<Mesh>               _circleLineMesh     = nullptr;
    std::shared_ptr<Shader>             _colliderShader     = nullptr;
    std::vector<RenderLayer>            _layers;

private:
    RenderLayer* FindLayer(const std::string& layerName);
    void RenderCollider(ID3D11DeviceContext* context, const std::vector<std::unique_ptr<GameObject>>& objects, const Matrix& view, const Matrix& projection);
    void UpdateRenderList(const std::vector<std::unique_ptr<GameObject>>& objects);

public:
    bool Initialize(ID3D11Device* device, ResourceManager* resourceManager);
    void Render(ID3D11DeviceContext* context, const std::vector<std::unique_ptr<GameObject>>& objects, const CameraComponent& camera);
    void CreateLayer(const std::string& layerName, int priority, bool sortY = false);
    
    const std::vector<RenderLayer>& GetLayers() const;

public:
    GameObject* Pick(const std::vector<std::unique_ptr<GameObject>>& objects, const Vector2& point);
};

