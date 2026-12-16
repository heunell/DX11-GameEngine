#pragma once
#include "../Core/GameInfo.h"
#include "wrl.h"

class ConstantBuffer
{
public:
    ConstantBuffer()  = default;
    ~ConstantBuffer() = default;
    ConstantBuffer(const ConstantBuffer&)              = delete;
    ConstantBuffer(ConstantBuffer&&)                   = delete;
    ConstantBuffer& operator = (const ConstantBuffer&) = delete;
    ConstantBuffer& operator = (ConstantBuffer&&)      = delete;

private:
    Microsoft::WRL::ComPtr<ID3D11Buffer> _buffer   = nullptr;
    unsigned int                         _byteSize = 0;
    unsigned int                         _register = 0;

public:
    bool Initialize(ID3D11Device* device, unsigned int byteSize, unsigned int registerSlot);
    void UpdateAndBind(ID3D11DeviceContext* context, const void* data);
};

