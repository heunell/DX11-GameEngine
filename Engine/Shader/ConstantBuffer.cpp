#include "ConstantBuffer.h"

bool ConstantBuffer::Initialize(ID3D11Device* device, unsigned int byteSize, unsigned int registerSlot)
{
	_byteSize = byteSize;
	_register = registerSlot;

	D3D11_BUFFER_DESC desc = {};
	desc.ByteWidth         = _byteSize;
	desc.Usage             = D3D11_USAGE_DYNAMIC;
	desc.BindFlags         = D3D11_BIND_CONSTANT_BUFFER;
	desc.CPUAccessFlags    = D3D11_CPU_ACCESS_WRITE;

	if (FAILED(device->CreateBuffer(&desc, nullptr, _buffer.GetAddressOf())))
		return false;
	return true;
}

void ConstantBuffer::UpdateAndBind(ID3D11DeviceContext* context, const void* data)
{
	D3D11_MAPPED_SUBRESOURCE mapped = {};
	if (SUCCEEDED(context->Map(_buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
	{
		memcpy(mapped.pData, data, _byteSize);
		context->Unmap(_buffer.Get(), 0);
	}
	context->VSSetConstantBuffers(_register, 1, _buffer.GetAddressOf());
	context->PSSetConstantBuffers(_register, 1, _buffer.GetAddressOf());
}
