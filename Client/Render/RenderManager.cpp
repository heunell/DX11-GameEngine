#include "RenderManager.h"
#include "../Component/SpriteComponent.h"


bool RenderManager::Initialize(ID3D11Device* device, unsigned int width, unsigned int height)
{
    _transformBuffer = std::make_unique<ConstantBuffer>();
    if (!_transformBuffer->Initialize(device, sizeof(TransformBufferData), 0))
        return false;
    _projMatrix = DirectX::XMMatrixOrthographicLH((float)width, (float)height, 0.0f, 1.f);
    _renderStateManager = std::make_unique<RenderStateManager>();
    if (!_renderStateManager->Initialize(device))
        return false;
    _alphaBlendState = _renderStateManager->Find("AlphaBlend");
    return true;
}

void RenderManager::Render(ID3D11DeviceContext* context, const std::vector<std::unique_ptr<GameObject>>& objects)
{
    _alphaBlendState->SetState(context);

    for (const auto& obj : objects)
    {
        for(const auto& component : obj->GetComponents())
        {
            auto* sprite = dynamic_cast<SpriteComponent*>(component.get());
            if (!sprite || !sprite->GetMesh() || !sprite->GetShader())
                continue;

            TransformBufferData constantbufferData;
            constantbufferData.World = sprite->GetRenderMatrix();
            constantbufferData.View  = _viewMatrix;
            constantbufferData.Projection = _projMatrix;
            constantbufferData.World.Transpose();
            constantbufferData.View.Transpose();
            constantbufferData.Projection.Transpose();

            _transformBuffer->UpdateAndBind(context, &constantbufferData);

            if (sprite->GetTexture())
                sprite->GetTexture()->Bind(context, 0);

            sprite->GetShader()->Bind(context);
            sprite->GetMesh()->Render(context);
        }
    }

    _alphaBlendState->ResetState(context);
}