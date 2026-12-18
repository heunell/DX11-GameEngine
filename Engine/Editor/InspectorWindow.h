#pragma once
#include "EditorWindow.h"

class ImGuiManager;
class Transform;
class SceneComponent;
class SpriteComponent;
class CameraComponent;
class ColliderComponent;

class InspectorWindow : public EditorWindow
{
public:
	InspectorWindow(ImGuiManager* manager) : EditorWindow("Inspector"), _manager(manager) {}

private:
	ImGuiManager* _manager = nullptr;

private:
	void DrawTransform(Transform*			transform);
	void DrawLocalTransform(SceneComponent* component);
	void DrawSprite(SpriteComponent*		sprite);
	void DrawCamera(CameraComponent*		camera);
	void DrawCollider(ColliderComponent*	collider);

public:
	void Draw() override;
};

