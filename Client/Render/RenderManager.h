#pragma once
#include "../Core/GameInfo.h"
#include "../Shader/ConstantBuffer.h"
#include "../Object/GameObject.h"
#include "../Component/CameraComponent.h"
#include "RenderStateManager.h"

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

public:
    bool Initialize(ID3D11Device* device);
    void Render(ID3D11DeviceContext* context, const std::vector<std::unique_ptr<GameObject>>& objects, const CameraComponent& camera);
};

