#include "RenderManager.h"
#include "../Component/SpriteComponent.h"
#include "../Component/ColliderBox2D.h"
#include "../Component/ColliderCircle.h"
#include "../Asset/ResourceManager.h"

bool RenderManager::Initialize(ID3D11Device* device, ResourceManager* resourceManager)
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
    _colliderBuffer = std::make_unique<ConstantBuffer>();
    if (!_colliderBuffer->Initialize(device, sizeof(ColliderBufferData), 2))
        return false;
    _box2DLineMesh  = resourceManager->GetMesh("Box2DLine");
    _circleLineMesh = resourceManager->GetMesh("CircleLine");
    _colliderShader = resourceManager->GetShader("ColliderShader");
    if (!_box2DLineMesh || !_circleLineMesh || !_colliderShader)
        return false;
    
    // Render Order
    CreateLayer("Back",    0);
    CreateLayer("Default", 1, true);

    return true;
}

void RenderManager::Render(ID3D11DeviceContext* context, const std::vector<std::unique_ptr<GameObject>>& objects, const CameraComponent& camera)
{
    UpdateRenderList(objects);

    const Matrix view = camera.GetViewMatrix(); // 프레임당 한 번만 계산
    const Matrix proj = camera.GetProjMatrix();
    
    _alphaBlendState->SetState(context);

    for (const auto& layer : _layers)
    {
        for (auto* sprite : layer.RenderList)
        {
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
    RenderCollider(context, objects, view, proj);
}

RenderLayer* RenderManager::FindLayer(const std::string& layerName)
{
    for (auto& layer : _layers)
        if (layer.Name == layerName)
            return &layer;
    return nullptr;
}

void RenderManager::RenderCollider(ID3D11DeviceContext* context, const std::vector<std::unique_ptr<GameObject>>& objects, const Matrix& view, const Matrix& projection)
{
    _colliderShader->Bind(context);

    for (const auto& obj : objects)
    {
        for (const auto& component : obj->GetComponents())
        {
            auto* collider = dynamic_cast<ColliderComponent*>(component.get());
            if (!collider)
                continue;

            TransformBufferData constantBufferData;
            constantBufferData.World = collider->GetRenderMatrix();
            constantBufferData.View = view;
            constantBufferData.Projection = projection;
            constantBufferData.World.Transpose();
            constantBufferData.View.Transpose();
            constantBufferData.Projection.Transpose();
            _transformBuffer->UpdateAndBind(context, &constantBufferData);
            
            ColliderBufferData colliderData;
            colliderData.Color = collider->IsColliding() ? Vector4(1.0f, 0.0f, 0.0f, 1.0f) : Vector4(0.0f, 1.0f, 0.0f, 1.0f); // 충돌(o) : 빨강 || 충돌(x) : 초록
            _colliderBuffer->UpdateAndBind(context, &colliderData);
            if (dynamic_cast<ColliderCircle*>(collider))
                _circleLineMesh->Render(context);
            else
                _box2DLineMesh->Render(context);
        }
    }
}

void RenderManager::UpdateRenderList(const std::vector<std::unique_ptr<GameObject>> &objects)
{
    for(auto& layer : _layers)
        layer.RenderList.clear();

    for(const auto& obj : objects)
    {
        for(const auto& component : obj->GetComponents())
        {
            auto* sprite = dynamic_cast<SpriteComponent*>(component.get());
            if(!sprite || !sprite->GetMesh() || !sprite->GetShader())
                continue;
            RenderLayer* layer = FindLayer(sprite->GetLayerName());
            if(!layer)
            {
                assert(false);
                continue;
            }
            layer->RenderList.push_back(sprite);
        }
    }

    for(auto& layer : _layers)
    {
        if(!layer.SortY)
            continue;
        
        std::stable_sort(layer.RenderList.begin(), layer.RenderList.end(),
                        [](const SpriteComponent* a, const SpriteComponent* b)
                        { return a->GetSortY() > b->GetSortY(); });
    }
}

void RenderManager::CreateLayer(const std::string& layerName, int priority, bool sortY)
{
    RenderLayer layer;
    layer.Name     = layerName;
    layer.Priority = priority;
    layer.SortY    = sortY;
    _layers.push_back(layer);
    std::sort(_layers.begin(), _layers.end(), [](const RenderLayer& a, const RenderLayer& b) { return a.Priority < b.Priority; });
}

const std::vector<RenderLayer> &RenderManager::GetLayers() const
{
    return _layers;
}

GameObject *RenderManager::Pick(const std::vector<std::unique_ptr<GameObject>> &objects, const Vector2 &point)
{
    UpdateRenderList(objects);
    for(auto layer = _layers.rbegin(); layer != _layers.rend(); ++layer)
    {
        for(auto sprite = layer->RenderList.rbegin(); sprite != layer->RenderList.rend(); ++sprite)
        {
            Matrix  inverse = Matrix::StaticInverse((*sprite)->GetRenderMatrix());
            Vector3 local   = Vector3(point.x, point.y, 0.0f).TransformCoord(inverse);
            if(fabsf(local.x) <= 0.5f && fabsf(local.y) <= 0.5f)
                return (*sprite)->GetOwner();
        }
    }
    return nullptr;
}
