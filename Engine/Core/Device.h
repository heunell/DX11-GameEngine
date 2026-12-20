#pragma once
#include "GameInfo.h"
#include "wrl.h"
#include "Flag.h"

class Device
{
public:
	Device() = default;
	~Device() = default;
	Device(const Device&)			   = delete;
	Device(Device&&)				   = delete;
	Device& operator = (const Device&) = delete;
	Device& operator = (Device&&)	   = delete;

private:
	Microsoft::WRL::ComPtr<ID3D11Device>		   _device		     = nullptr;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext>	   _context			 = nullptr;
	Microsoft::WRL::ComPtr<IDXGISwapChain>		   _swapChain        = nullptr;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> _renderTargetView = nullptr;
	Microsoft::WRL::ComPtr<ID3D11DepthStencilView> _depthStencilView = nullptr;

private:
	bool CreateRenderTarget(unsigned int width, unsigned int height);

public:
	ID3D11Device*		    GetDevice()			  const { return _device.Get(); }
	ID3D11DeviceContext*    GetContext()		  const { return _context.Get(); }
	IDXGISwapChain*		    GetSwapChain()		  const { return _swapChain.Get(); }
	ID3D11RenderTargetView* GetRenderTargetView() const { return _renderTargetView.Get(); }
	ID3D11DepthStencilView* GetDepthStencilView() const { return _depthStencilView.Get(); }

public:
	bool Initialize(HWND hWnd, unsigned int width, unsigned int height);
	bool Resize(unsigned int width, unsigned int height);
	void BindBackBuffer();
	void ClearBackBuffer(const float clearColor[4]);
	void Present();
};