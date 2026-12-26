#pragma once
#include "EditorWindow.h"

class Engine;
class ImGuiManager;
class GameObject;
class Component;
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
	void SetSpriteShader(SpriteComponent* sprite, bool isTexture); 
	bool DrawHeader(const char* label, Component* component);

	void DrawAddComponent(GameObject*       object);
	void DrawTexture(SpriteComponent*       sprite);
	void DrawAnimation(SpriteComponent*     sprite);
	void DrawLayer(SpriteComponent*         sprite);
	void DrawTransform(Transform*			transform);
	void DrawLocalTransform(SceneComponent* component);
	void DrawSprite(SpriteComponent*		sprite);
	void DrawCamera(CameraComponent*		camera);
	void DrawCollider(ColliderComponent*	collider);

public:
	void Draw() override;
};

