#pragma once
#include "EditorWindow.h"

class Engine;
class ImGuiManager;
class Transform;
class SceneComponent;
class SpriteComponent;
class CameraComponent;
class ColliderComponent;

class InspectorWindow : public EditorWindow
{
public:
	InspectorWindow(Engine* engine, ImGuiManager* manager) : EditorWindow("Inspector"), _engine(engine), _manager(manager) {}

private:
	Engine*		  _engine  = nullptr;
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

