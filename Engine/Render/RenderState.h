#pragma once
#include "../Core/GameInfo.h"

class RenderState
{
public:
	RenderState()		   = default;
	virtual ~RenderState() = default;
	RenderState(const RenderState&)				 = delete;
	RenderState(RenderState&&)					 = delete;
	RenderState& operator = (const RenderState&) = delete;
	RenderState& operator = (RenderState&&)		 = delete;

public:
	virtual void SetState(ID3D11DeviceContext* context)   = 0;   // 지금 상태를 보관하고 이 상태를 적용
	virtual void ResetState(ID3D11DeviceContext* context) = 0;   // 보관해둔 이전 상태로 복구
};