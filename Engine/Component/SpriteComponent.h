#pragma once
#include "SceneComponent.h"
#include "../Asset/Mesh.h"
#include "../Asset/Texture.h"
#include "../Shader/Shader.h"
#include "../Animation/AnimationSequence2DInstance.h"

class SpriteComponent : public SceneComponent
{
private:
	std::shared_ptr<Mesh>	                     _mesh	    = nullptr;
	std::shared_ptr<Shader>                      _shader    = nullptr;
	std::shared_ptr<Texture>                     _texture   = nullptr;
	std::unique_ptr<AnimationSequence2DInstance> _animation = nullptr;
	Vector2					 _size	  = Vector2(1.0f, 1.0f); // 원본 픽셀 크기(scale = 배율)
	Vector2                  _startUV = Vector2(0.0f, 0.0f);
	Vector2                  _endUV   = Vector2(1.0f, 1.0f);

public:
	void SetMesh   (std::shared_ptr<Mesh>    mesh);
	void SetShader (std::shared_ptr<Shader>  shader);
	void SetTexture(std::shared_ptr<Texture> texture);
	void SetSize   (float width, float height);

	std::shared_ptr<Mesh>    GetMesh()    const;
	std::shared_ptr<Shader>  GetShader()  const;
	std::shared_ptr<Texture> GetTexture() const;
	
	Matrix GetRenderMatrix() const; // 크기 * 월드
	float GetSortY() const;

	AnimationSequence2DInstance* CreateAnimation();
	AnimationSequence2DInstance* GetAnimation() const;
	void Update(float deltaTime) override;
	void RemoveAnimation();
	const Vector2& GetStartUV()  const;
	const Vector2& GetEndUV()    const;
	const Vector2& GetSize()     const;

public:
	const char* GetTypeName() const override;
	void Save(std::ostream& file, Engine* engine) const override;
	void Load(const std::string& key, std::istream& line, Engine* engine) override;
};

