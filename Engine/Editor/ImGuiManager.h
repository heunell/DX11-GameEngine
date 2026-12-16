#pragma once
#include "../Core/GameInfo.h"

class ImGuiManager
{
public:
	ImGuiManager() = default;
	~ImGuiManager();
	ImGuiManager(const ImGuiManager&)              = delete;
	ImGuiManager(ImGuiManager&&)	               = delete;
	ImGuiManager& operator = (const ImGuiManager&) = delete;
	ImGuiManager& operator = (ImGuiManager&&)	   = delete;

private:
    bool _showDemo = false;

public:
	bool Initialize(HWND hWnd, ID3D11Device* device, ID3D11DeviceContext* context);
	void Update();
	void Render();

public:
	static bool WndProcHandler(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
};
