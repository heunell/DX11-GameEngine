#pragma once
#include "EditorWindow.h"

class ImGuiManager;
class SpriteComponent;
class CameraComponent;

class InspectorWindow : public EditorWindow
{
public:
	InspectorWindow(ImGuiManager* manager) : EditorWindow("Inspector"), _manager(manager) {}

private:
	ImGuiManager* _manager = nullptr;

private:
	void DrawSprite(SpriteComponent* sprite);
	void DrawCamera(CameraComponent* camera);

public:
	void Draw() override;
};

