#pragma once
#include "EditorWindow.h"
#include "Gizmo.h"

class Engine;
class ImGuiManager;
class GameObject;

class ViewportWindow : public EditorWindow
{
public:
	ViewportWindow(Engine* engine, ImGuiManager* manager) : EditorWindow("Viewport"), _engine(engine), _manager(manager) {}

private:
	Engine* 	  _engine  = nullptr;
	ImGuiManager* _manager = nullptr;
	bool    	  _isDrag  = false;
	Gizmo         _gizmo;

private:
	void MoveCamera(bool hovered);
	void EditObject(bool hovered, const Vector2& center);
	void DrawOutline(GameObject* object, const Vector2& center);

public:
	void Draw() override;
};

