#include "SpriteComponent.h"

void SpriteComponent::SetMesh(std::shared_ptr<Mesh> mesh)
{
    _mesh = std::move(mesh);
}

void SpriteComponent::SetShader(std::shared_ptr<Shader> shader)
{
    _shader = std::move(shader);
}

//void SpriteComponent::SetTexture(std::shared_ptr<Texture> texture)
//{
//    _texture = std::move(texture);
//    if (_texture)
//        _size = { (float)_texture->GetWidth(), (float)_texture->GetHeight() };
//}
//
//void SpriteComponent::SetSize(float width, float height)
//{
//    _size = { width, height };
//}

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

//DirectX::XMMATRIX SpriteComponent::GetRenderMatrix() const
//{
//    return DirectX::XMMatrixScaling(_size.x, _size.y, 1.0f) * GetWorldMatrix();
//}

Matrix SpriteComponent::GetRenderMatrix() const
{
    Matrix size;
    size.Scaling(_size); // Vector2 → (x, y, 1)
    return size * GetWorldMatrix();
}