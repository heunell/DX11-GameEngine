#pragma once
#include "../Core/GameInfo.h"
#include "wrl.h"

class Texture
{
public:
	Texture()  = default;
	~Texture() = default;
	Texture(const Texture&)              = delete;
	Texture(Texture&&)		             = delete;
	Texture& operator = (const Texture&) = delete;
	Texture& operator = (Texture&&)		 = delete;

private:
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> _srv = nullptr;
	unsigned int _width  = 0;
	unsigned int _height = 0;

public:
	bool Initialize(ID3D11Device* device,  const wchar_t* filePath);
	void Bind(ID3D11DeviceContext* context, unsigned int slot = 0);

	unsigned int GetWidth()  const { return _width;  }
	unsigned int GetHeight() const { return _height; }
};

