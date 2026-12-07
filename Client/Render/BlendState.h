#pragma once
#include "RenderState.h"
#include "wrl.h"

class BlendState : public RenderState
{
private:
	Microsoft::WRL::ComPtr<ID3D11BlendState>    _state	            = nullptr;
	Microsoft::WRL::ComPtr<ID3D11BlendState>    _prevState          = nullptr;
	std::vector<D3D11_RENDER_TARGET_BLEND_DESC> _descs;								// Render Target 0~7번별 설정
	unsigned int								_sampleMask	        = 0xffffffff;
	unsigned int								_prevSampleMask     = 0;
	float										_prevBlendFactor[4] = {};

public:
	void SetState(ID3D11DeviceContext* context)   override;
	void ResetState(ID3D11DeviceContext* context) override;
	void AddBlendInfo(bool			 blendEnable           = true,
					  D3D11_BLEND    srcBlend              = D3D11_BLEND_SRC_ALPHA,
					  D3D11_BLEND    destBlend             = D3D11_BLEND_INV_SRC_ALPHA,
					  D3D11_BLEND_OP blendOp               = D3D11_BLEND_OP_ADD,
		              D3D11_BLEND    srcBlendAlpha         = D3D11_BLEND_ONE,
		              D3D11_BLEND    destBlendAlpha        = D3D11_BLEND_ZERO,
		              D3D11_BLEND_OP blendOpAlpha          = D3D11_BLEND_OP_ADD,
		              UINT8			 renderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL);
	bool CreateState(ID3D11Device* device, bool alphaToCoverageEnable, bool independentBlendEnable);
};

