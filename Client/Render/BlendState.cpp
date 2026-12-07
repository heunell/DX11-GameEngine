#include "BlendState.h"

void BlendState::SetState(ID3D11DeviceContext* context)
{
    // 현재 상태를 받아서 보관해두고, 이 상태를 적용 (Blend Factor 는 안쓰니까 nullptr)
    context->OMGetBlendState(_prevState.ReleaseAndGetAddressOf(), _prevBlendFactor, &_prevSampleMask);
    context->OMSetBlendState(_state.Get(), nullptr, _sampleMask);
}

void BlendState::ResetState(ID3D11DeviceContext* context)
{
    context->OMSetBlendState(_prevState.Get(), _prevBlendFactor, _prevSampleMask);
}

void BlendState::AddBlendInfo(bool blendEnable, D3D11_BLEND srcBlend, D3D11_BLEND destBlend, D3D11_BLEND_OP blendOp, D3D11_BLEND srcBlendAlpha, D3D11_BLEND destBlendAlpha, D3D11_BLEND_OP blendOpAlpha, UINT8 renderTargetWriteMask)
{
	D3D11_RENDER_TARGET_BLEND_DESC desc = {};
	desc.BlendEnable                    = blendEnable;
	desc.SrcBlend                       = srcBlend;			// 새로 그리는 색에 곱할 값
	desc.DestBlend                      = destBlend;		// 이미 그려진 배경색에 곱할 값
	desc.BlendOp                        = blendOp;
	desc.SrcBlendAlpha                  = srcBlendAlpha;
	desc.DestBlendAlpha                 = destBlendAlpha;
	desc.BlendOpAlpha		            = blendOpAlpha;
	desc.RenderTargetWriteMask          = renderTargetWriteMask;
	_descs.push_back(desc);
}

bool BlendState::CreateState(ID3D11Device* device, bool alphaToCoverageEnable, bool independentBlendEnable)
{
	if (_descs.empty() || _descs.size() > 8)		// 렌더 타겟은 최대 8개
		return false;

	D3D11_BLEND_DESC desc		= {};
	desc.AlphaToCoverageEnable  = alphaToCoverageEnable;
	desc.IndependentBlendEnable = independentBlendEnable;
	memcpy(desc.RenderTarget, _descs.data(), sizeof(D3D11_RENDER_TARGET_BLEND_DESC) * _descs.size());

	if (FAILED(device->CreateBlendState(&desc, _state.GetAddressOf())))
		return false;

	return true;
}