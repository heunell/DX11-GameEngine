#pragma once
#include "../Core/GameInfo.h"
#include "EditorWindow.h"

class Engine;
class GameObject;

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
    bool        _showDemo = false;
	Engine*     _engine   = nullptr;
	GameObject* _selected = nullptr;

private:
	std::vector<std::unique_ptr<EditorWindow>> _windows;

private:
	void ValidateSelection();
	void DrawToolbar();

public:
	GameObject* GetSelected() const;
	void        SetSelected(GameObject* object);
	void        DeleteSelected();
public:
	bool Initialize(Engine* engine);
	void Update();
	void Render();

public:
	static bool WndProcHandler(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
};
