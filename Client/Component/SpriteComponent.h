#pragma once
#include "SceneComponent.h"
#include "../Asset/Mesh.h"
#include "../Asset/Texture.h"
#include "../Shader/Shader.h"

class SpriteComponent : public SceneComponent
{
private:
	std::shared_ptr<Mesh>	 _mesh	  = nullptr;
	std::shared_ptr<Shader>  _shader  = nullptr;
	std::shared_ptr<Texture> _texture = nullptr;
	//DirectX::XMFLOAT2		 _size	  = { 1.0f, 1.0f }; // 원본 픽셀 크기(scale = 배율)
	Vector2					 _size	  = Vector2(1.0f, 1.0f); // 원본 픽셀 크기(scale = 배율)
public:
	void SetMesh   (std::shared_ptr<Mesh>    mesh);
	void SetShader (std::shared_ptr<Shader>  shader);
	void SetTexture(std::shared_ptr<Texture> texture);
	void SetSize   (float width, float height);

	std::shared_ptr<Mesh>    GetMesh()    const;
	std::shared_ptr<Shader>  GetShader()  const;
	std::shared_ptr<Texture> GetTexture() const;
	
	//DirectX::XMMATRIX GetRenderMatrix() const; // 크기 * 월드
	Matrix GetRenderMatrix() const; // 크기 * 월드
};

