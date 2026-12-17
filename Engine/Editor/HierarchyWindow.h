#pragma once
#include "EditorWindow.h"

class Engine;
class GameObject;

class HierarchyWindow : public EditorWindow
{
public:
	HierarchyWindow(Engine* engine) : EditorWindow("Hierarchy"), _engine(engine) {}

private:
	Engine*		_engine	  = nullptr;
	GameObject* _selected = nullptr;

public:
	void Draw() override;
};

