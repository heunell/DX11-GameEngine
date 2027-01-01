#pragma once
#include "../Core/GameInfo.h"
#include "EditorWindow.h"
#include <filesystem>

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
	char        _sceneName[64] = {};

private:
	std::vector<std::unique_ptr<EditorWindow>> _windows;

private:
	void ValidateSelection();
	void DrawToolbar();
	void DrawFileMenu();
	void OpenScene(const std::filesystem::path& scenePath);
	bool SaveScene(const std::filesystem::path& scenePath);

public:
	GameObject* GetSelected() const;
	void        SetSelected(GameObject* object);
	void        DeleteSelected();
	bool        CheckSave();

public:
	bool Initialize(Engine* engine);
	void Update();
	void Render();

public:
	static bool WndProcHandler(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
};
