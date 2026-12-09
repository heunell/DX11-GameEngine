#include "RenderManager.h"
#include "../Component/SpriteComponent.h"


bool RenderManager::Initialize(ID3D11Device* device)
{
    _transformBuffer = std::make_unique<ConstantBuffer>();
    if (!_transformBuffer->Initialize(device, sizeof(TransformBufferData), 0))
        return false;
    _animation2DBuffer = std::make_unique<ConstantBuffer>();
    if (!_animation2DBuffer->Initialize(device, sizeof(Animation2DBufferData), 1))
        return false;
    _renderStateManager = std::make_unique<RenderStateManager>();
    if (!_renderStateManager->Initialize(device))
        return false;
    _alphaBlendState = _renderStateManager->Find("AlphaBlend");
    return true;
}

void RenderManager::Render(ID3D11DeviceContext* context, const std::vector<std::unique_ptr<GameObject>>& objects, const CameraComponent& camera)
{
    const Matrix view = camera.GetViewMatrix(); // 프레임당 한 번만 계산
    const Matrix proj = camera.GetProjMatrix();
    
    _alphaBlendState->SetState(context);
    
    for (const auto& obj : objects)
    {
        for (const auto& component : obj->GetComponents())
        {
            auto* sprite = dynamic_cast<SpriteComponent*>(component.get());
            if (!sprite || !sprite->GetMesh() || !sprite->GetShader())
                continue;
            TransformBufferData constantBufferData;
            constantBufferData.World      = sprite->GetRenderMatrix();
            constantBufferData.View       = view;
            constantBufferData.Projection = proj;
            constantBufferData.World.Transpose();
            constantBufferData.View.Transpose();
            constantBufferData.Projection.Transpose();
            _transformBuffer->UpdateAndBind(context, &constantBufferData);

            Animation2DBufferData animationData;
            animationData.StartUV = sprite->GetStartUV();
            animationData.EndUV   = sprite->GetEndUV();
            _animation2DBuffer->UpdateAndBind(context, &animationData);

            if (sprite->GetTexture())
                sprite->GetTexture()->Bind(context, 0);

            sprite->GetShader()->Bind(context);
            sprite->GetMesh()->Render(context);
        }
    }
    _alphaBlendState->ResetState(context);
}