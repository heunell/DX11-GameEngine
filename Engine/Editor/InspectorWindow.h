#pragma once
#include "EditorWindow.h"

class ImGuiManager;

class InspectorWindow : public EditorWindow
{
public:
	InspectorWindow(ImGuiManager* manager) : EditorWindow("Inspector"), _manager(manager) {}

private:
	ImGuiManager* _manager = nullptr;

public:
	void Draw() override;
};

