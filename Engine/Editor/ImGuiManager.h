#pragma once
#include "../Core/GameInfo.h"
#include "EditorWindow.h"

class Engine;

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

private:
	std::vector<std::unique_ptr<EditorWindow>> _windows;

public:
	bool Initialize(Engine* engine);
	void Update();
	void Render();

public:
	static bool WndProcHandler(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
};
