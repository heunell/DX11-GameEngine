#pragma once
#include "RenderState.h"

class RenderStateManager
{
public:
	RenderStateManager() = default;
	~RenderStateManager() = default;
	RenderStateManager(const RenderStateManager&) = delete;
	RenderStateManager(RenderStateManager&&) = delete;
	RenderStateManager& operator = (const RenderStateManager&) = delete;
	RenderStateManager& operator = (RenderStateManager&&) = delete;

private:
	std::unordered_map<std::string, std::shared_ptr<RenderState>> _states;

public:
	bool Initialize(ID3D11Device* device);
	std::shared_ptr<RenderState> Find(const std::string& name) const;
	void AddBlendInfo(const std::string& name, bool blendEnable = true,
		D3D11_BLEND	   srcBlend              = D3D11_BLEND_SRC_ALPHA,
		D3D11_BLEND	   destBlend             = D3D11_BLEND_INV_SRC_ALPHA,
		D3D11_BLEND_OP blendOp               = D3D11_BLEND_OP_ADD,
		D3D11_BLEND	   srcBlendAlpha         = D3D11_BLEND_ONE,
		D3D11_BLEND	   destBlendAlpha        = D3D11_BLEND_ZERO,
		D3D11_BLEND_OP blendOpAlpha          = D3D11_BLEND_OP_ADD,
		UINT8		   renderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL);
	bool CreateBlendState(ID3D11Device* device, const std::string& name, bool alphaToCoverageEnable, bool independentBlendEnable);
};

