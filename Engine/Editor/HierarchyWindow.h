#pragma once
#include "EditorWindow.h"

class Engine;
class ImGuiManager;

class HierarchyWindow : public EditorWindow
{
public:
	HierarchyWindow(Engine* engine, ImGuiManager* manager) : EditorWindow("Hierarchy"), _engine(engine), _manager(manager) {}

private:
	Engine*		  _engine  = nullptr;
	ImGuiManager* _manager = nullptr;

public:
	void Draw() override;
};

