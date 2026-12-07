#include "Texture.h"

bool Texture::Initialize(ID3D11Device* device, const wchar_t* filePath)
{
	DirectX::ScratchImage image;

	if (FAILED(DirectX::LoadFromWICFile(filePath, DirectX::WIC_FLAGS_NONE, nullptr, image)))
		return false;

	if (FAILED(DirectX::CreateShaderResourceView(device, image.GetImages(), image.GetImageCount(), image.GetMetadata(), _srv.GetAddressOf())))
		return false;

	_width  = (unsigned int)image.GetMetadata().width;
	_height = (unsigned int)image.GetMetadata().height;

	return true;
}

void Texture::Bind(ID3D11DeviceContext* context, unsigned int slot)
{
	context->PSSetShaderResources(slot, 1, _srv.GetAddressOf());
}
