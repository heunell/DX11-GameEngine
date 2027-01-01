#include "SpriteComponent.h"
#include "../Core/Engine.h"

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

const char* SpriteComponent::GetTypeName() const
{
    return "Sprite";
}

void SpriteComponent::Save(std::ostream& file, Engine* engine) const
{
    SceneComponent::Save(file, engine);
    ResourceManager* resourceManager = engine->GetResourceManager();
    file << "Mesh " << std::quoted(resourceManager->GetName(_mesh)) << '\n';
    file << "Shader " << std::quoted(resourceManager->GetName(_shader)) << '\n';
    
    if(!_animation)
    {
        file << "Texture " << std::quoted(resourceManager->GetName(_texture)) << '\n';
        file << "Size " << _size.x << ' ' << _size.y << '\n';
        return;
    }

    for (const auto& [name, animation] : _animation->GetAnimations())
    {
        file << "Animation " << std::quoted(name) << ' ' << std::quoted(resourceManager->GetName(animation->GetSequence())) << ' ' << animation->IsLoop() << ' ' << animation->GetPlayTime() << ' ' << animation->GetPlayScale() << ' ' << animation->IsReverse() << '\n';
        if(animation.get() == _animation->GetCurrentAnimation())
            file << "CurrentAnimation " << std::quoted(name) << '\n';
    }
}

void SpriteComponent::Load(const std::string& key, std::istream& line, Engine* engine)
{
    ResourceManager* resourceManager = engine->GetResourceManager();
    std::string name;
    if(key == "Mesh")
    {
        line >> std::quoted(name);
        SetMesh(resourceManager->GetMesh(name));
    }
    else if(key == "Shader")
    {
        line >> std::quoted(name);
        SetShader(resourceManager->GetShader(name));
    }
    else if(key == "Texture")
    {
        line >> std::quoted(name);
        SetTexture(resourceManager->GetTexture(name));
    }
    else if(key == "Size")
        line >> _size.x >> _size.y;
    else if(key == "Animation")
    {
        std::string sequence;
        bool  isLoop    = true;
        float playTime  = 1.0f;
        float playScale = 1.0f;
        bool  isReverse = false;
        line >> std::quoted(name) >> std::quoted(sequence) >> isLoop >> playTime >> playScale >> isReverse;
        if(!_animation)
            CreateAnimation();
        _animation->AddAnimation(resourceManager->GetAnimSequence2D(sequence), name, isLoop, playTime, playScale, isReverse);
    }
    else if(key == "CurrentAnimation")
    {
        line >> std::quoted(name);
        if(_animation)
            _animation->ChangeAnimation(name);
    }
    else
        SceneComponent::Load(key, line, engine);

}
