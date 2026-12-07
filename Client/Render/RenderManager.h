#pragma once
#include "../Core/GameInfo.h"
#include "../Shader/ConstantBuffer.h"
#include "../Object/GameObject.h"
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
    std::unique_ptr<RenderStateManager> _renderStateManager = nullptr;
    std::shared_ptr<RenderState>        _alphaBlendState    = nullptr; // 매 프레임 이름 검색을 피하려고 캐시
    Matrix                              _viewMatrix         = {};
    Matrix                              _projMatrix         = {};

public:
    bool Initialize(ID3D11Device* device, unsigned int width, unsigned int height);
    void Render(ID3D11DeviceContext* context, const std::vector<std::unique_ptr<GameObject>>& objects);
};

