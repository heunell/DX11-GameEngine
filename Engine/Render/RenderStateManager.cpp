#include "RenderStateManager.h"
#include "BlendState.h"

bool RenderStateManager::Initialize(ID3D11Device* device)
{
	// 기본 알파 블렌딩 : 결과 = 소스색 * a + 배경색 * (1 - a)   (AddBlendInfo의 기본 인자가 곧 이 설정)
	AddBlendInfo("AlphaBlend", true,
		D3D11_BLEND_SRC_ALPHA, D3D11_BLEND_INV_SRC_ALPHA, D3D11_BLEND_OP_ADD,
		D3D11_BLEND_ONE      , D3D11_BLEND_INV_SRC_ALPHA, D3D11_BLEND_OP_ADD);
	if (!CreateBlendState(device, "AlphaBlend", false, false))
		return false;
	return true;
}

std::shared_ptr<RenderState> RenderStateManager::Find(const std::string& name) const
{
	auto iterator = _states.find(name);
	return (iterator != _states.end()) ? iterator->second : nullptr;
}

void RenderStateManager::AddBlendInfo(const std::string& name, bool blendEnable, D3D11_BLEND srcBlend, D3D11_BLEND destBlend, D3D11_BLEND_OP blendOp, D3D11_BLEND srcBlendAlpha, D3D11_BLEND destBlendAlpha, D3D11_BLEND_OP blendOpAlpha, UINT8 renderTargetWriteMask)
{
	auto state = std::dynamic_pointer_cast<BlendState>(Find(name));
	if (!state)
	{
		state = std::make_shared<BlendState>();
		_states[name] = state;
	}

	state->AddBlendInfo(blendEnable, srcBlend, destBlend, blendOp, srcBlendAlpha, destBlendAlpha, blendOpAlpha, renderTargetWriteMask);
}

bool RenderStateManager::CreateBlendState(ID3D11Device* device, const std::string& name, bool alphaToCoverageEnable, bool independentBlendEnable)
{
	auto state = std::dynamic_pointer_cast<BlendState>(Find(name));
	if (!state)
		return false;

	if (!state->CreateState(device, alphaToCoverageEnable, independentBlendEnable))
	{
		_states.erase(name);		// 만들다 실패한 상태가 이름만 남지 않게 정리
		return false;
	}

	return true;
}
