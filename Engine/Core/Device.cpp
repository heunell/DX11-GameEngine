#include "Device.h"

bool Device::Initialize(HWND hWnd, unsigned int width, unsigned int height)
{
	DXGI_SWAP_CHAIN_DESC swapChainDesc               = {};
	swapChainDesc.BufferDesc.Width                   = width;
	swapChainDesc.BufferDesc.Height                  = height;
	swapChainDesc.BufferDesc.Format                  = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.BufferDesc.RefreshRate.Numerator   = 60;
	swapChainDesc.BufferDesc.RefreshRate.Denominator = 1;
	swapChainDesc.BufferDesc.Scaling				 = DXGI_MODE_SCALING_UNSPECIFIED;
	swapChainDesc.BufferDesc.ScanlineOrdering		 = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;

	swapChainDesc.SampleDesc.Count					 = 1;
	swapChainDesc.SampleDesc.Quality				 = 0;

	swapChainDesc.BufferUsage						 = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	swapChainDesc.BufferCount						 = 1;

	swapChainDesc.OutputWindow						 = hWnd;
	swapChainDesc.Windowed							 = TRUE;
	swapChainDesc.SwapEffect						 = DXGI_SWAP_EFFECT_DISCARD;

	unsigned int flag = D3D11_CREATE_DEVICE_BGRA_SUPPORT;

#ifdef _DEBUG
	flag |= D3D11_CREATE_DEVICE_DEBUG;
#endif

	D3D_FEATURE_LEVEL featureLevel = D3D_FEATURE_LEVEL_11_0;
	if (FAILED(D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flag, &featureLevel, 1, D3D11_SDK_VERSION, &swapChainDesc, _swapChain.GetAddressOf(), _device.GetAddressOf(), nullptr, _context.GetAddressOf())))
		return false;

	return CreateRenderTarget(width, height);
}

bool Device::Resize(unsigned int width, unsigned int height)
{
	_context->OMSetRenderTargets(0, nullptr, nullptr);
	_renderTargetView.Reset();
	if (FAILED(_swapChain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0)))
		return false;
	return CreateRenderTarget(width, height);
}

void Device::BindBackBuffer()
{
	_context->OMSetRenderTargets(1, _renderTargetView.GetAddressOf(), nullptr);
}

bool Device::CreateRenderTarget(unsigned int width, unsigned int height)
{
	Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer = nullptr;
	if (FAILED(_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)backBuffer.GetAddressOf())))
		return false;
	if (FAILED(_device->CreateRenderTargetView(backBuffer.Get(), nullptr, _renderTargetView.GetAddressOf())))
		return false;
	_context->OMSetRenderTargets(1, _renderTargetView.GetAddressOf(), nullptr);

	D3D11_VIEWPORT viewport = {};
	viewport.TopLeftX       = 0.f;
	viewport.TopLeftY       = 0.f;
	viewport.Width          = (float)width;
	viewport.Height         = (float)height;
	viewport.MinDepth       = 0.f;
	viewport.MaxDepth       = 1.f;
	_context->RSSetViewports(1, &viewport);
	return true;
}

void Device::ClearBackBuffer(const float clearColor[4])
{
	_context->ClearRenderTargetView(_renderTargetView.Get(), clearColor);
}

void Device::Present()
{
	_swapChain->Present(1, 0); // 0, 0 의 첫 번쨰 인자 0은 모니터 주사율을 안기다리고 GPU가 가능한만큼 최대속도로 프레임을 돌림 1로 바꿔서 모니터 주사율에 맞게 프레임 고정하기 == v-sync 활성화 
}