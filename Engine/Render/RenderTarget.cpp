#include "RenderTarget.h"

bool RenderTarget::Initialize(ID3D11Device* device, unsigned int width, unsigned int height)
{
    _width  = width;
    _height = height;

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width                = width;
    desc.Height               = height;
    desc.MipLevels            = 1;
    desc.ArraySize            = 1;
    desc.Format               = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.SampleDesc.Count     = 1;
    desc.Usage                = D3D11_USAGE_DEFAULT;
    desc.BindFlags            = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

    Microsoft::WRL::ComPtr<ID3D11Texture2D> texture = nullptr;
    if (FAILED(device->CreateTexture2D(&desc, nullptr, texture.GetAddressOf())))
        return false;

    if (FAILED(device->CreateRenderTargetView(texture.Get(), nullptr, _renderTargetView.ReleaseAndGetAddressOf())))
        return false;

    if(FAILED(device->CreateShaderResourceView(texture.Get(), nullptr, _srv.ReleaseAndGetAddressOf())))
        return false;

    return true;
}

void RenderTarget::Bind(ID3D11DeviceContext* context)
{
    context->OMSetRenderTargets(1, _renderTargetView.GetAddressOf(), nullptr);
    D3D11_VIEWPORT viewport = {};
    viewport.TopLeftX       = 0.f;
    viewport.TopLeftY       = 0.f;
    viewport.Width          = (float)_width;
    viewport.Height         = (float)_height;
    viewport.MinDepth       = 0.f;
    viewport.MaxDepth       = 1.f;
    context->RSSetViewports(1, &viewport);
}

void RenderTarget::Clear(ID3D11DeviceContext* context, const float clearColor[4])
{
    context->ClearRenderTargetView(_renderTargetView.Get(), clearColor);
}

ID3D11ShaderResourceView* RenderTarget::GetSRV() const
{
    return _srv.Get();
}

unsigned int RenderTarget::GetWidth() const
{
    return _width;
}

unsigned int RenderTarget::GetHeight() const
{
    return _height;
}
