#pragma once
#include "../Core/GameInfo.h"
#include "wrl.h"

class RenderTarget
{
public:
	RenderTarget()  = default;
	~RenderTarget() = default;
	RenderTarget(const RenderTarget&)              = delete;
	RenderTarget(RenderTarget&&)                   = delete;
	RenderTarget& operator = (const RenderTarget&) = delete;
	RenderTarget& operator = (RenderTarget&&)	   = delete;

private:
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView>	 _renderTargetView = nullptr;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> _srv			   = nullptr;

	unsigned int _width  = 0;
	unsigned int _height = 0;

public:
	bool Initialize(ID3D11Device* device, unsigned int width, unsigned int height);
	void Bind(ID3D11DeviceContext* context);
	void Clear(ID3D11DeviceContext* context, const float clearColor[4]);

	ID3D11ShaderResourceView* GetSRV() const;
	unsigned int GetWidth()  const;
	unsigned int GetHeight() const;
};

