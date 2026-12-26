#include "SpriteComponent.h"

void SpriteComponent::SetMesh(std::shared_ptr<Mesh> mesh)
{
    _mesh = std::move(mesh);
}

void SpriteComponent::SetShader(std::shared_ptr<Shader> shader)
{
    _shader = std::move(shader);
}

void SpriteComponent::SetTexture(std::shared_ptr<Texture> texture)
{
    _texture = std::move(texture);
    if (_texture)
        _size = Vector2((float)_texture->GetWidth(), (float)_texture->GetHeight());
}

void SpriteComponent::SetSize(float width, float height)
{
    _size = Vector2(width, height);
}

std::shared_ptr<Mesh> SpriteComponent::GetMesh() const
{
    return _mesh;
}

std::shared_ptr<Shader> SpriteComponent::GetShader() const
{
    return _shader;
}

std::shared_ptr<Texture> SpriteComponent::GetTexture() const
{
    return _texture;
}

Matrix SpriteComponent::GetRenderMatrix() const
{
    Matrix size;
    size.Scaling(_size); // Vector2 → (x, y, 1)
    return size * GetWorldMatrix();
}

float SpriteComponent::GetSortY() const
{
    return Vector3(0.0f, -0.5f, 0.0f).TransformCoord(GetRenderMatrix()).y; // Quad 의 범위가 -0.5 ~ 0.5 라서 가운데가 0, -0.5
}

AnimationSequence2DInstance* SpriteComponent::CreateAnimation()
{
    _animation = std::make_unique<AnimationSequence2DInstance>();
    return _animation.get();
}

AnimationSequence2DInstance* SpriteComponent::GetAnimation() const
{
    return _animation.get();
}

void SpriteComponent::Update(float deltaTime)
{
    if (!_animation)
        return;
    _animation->Update(deltaTime);
    AnimationSequence2DData* current = _animation->GetCurrentAnimation();
    if (!current)
        return;
    auto sequence = current->GetSequence();
    const AnimationFrameData& frame = sequence->GetFrameData(current->GetFrame());
    Vector2 textureSize((float)sequence->GetTexture()->GetWidth(), (float)sequence->GetTexture()->GetHeight());
    _texture = sequence->GetTexture();
    _size    = frame.Size;
    _startUV = frame.Start / textureSize;
    _endUV   = (frame.Start + frame.Size) / textureSize;
}

void SpriteComponent::RemoveAnimation()
{
    _animation = nullptr;
    _startUV   = Vector2(0.0f, 0.0f);
    _endUV     = Vector2(1.0f, 1.0f);
}

const Vector2& SpriteComponent::GetStartUV() const
{
    return _startUV;
}

const Vector2& SpriteComponent::GetEndUV() const
{
    return _endUV;
}

const Vector2& SpriteComponent::GetSize() const
{
    return _size;
}
