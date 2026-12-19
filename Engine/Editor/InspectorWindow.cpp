#include "InspectorWindow.h"
#include "ImGuiManager.h"
#include "../Core/Engine.h"
#include "../Object/GameObject.h"
#include "../Component/SpriteComponent.h"
#include "../Component/CameraComponent.h"
#include "../Component/ColliderBox2D.h"
#include "../Component/ColliderCircle.h"
#include "imgui/imgui.h"
#include <typeinfo>

void InspectorWindow::Draw()
{
	if (!ImGui::Begin(_name.c_str(), &_isOpen))
	{
		ImGui::End();
		return;
	}
	GameObject* selected = _manager->GetSelected();
	if (!selected)
	{
		ImGui::TextDisabled("No Object Selected");
		ImGui::End();
		return;
	}
	ImGui::Text("%s", selected->GetName().c_str());
	ImGui::Separator();
	Transform* transform = selected->GetTransform();
	if (transform && ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen))
		DrawTransform(transform);
	// Component Inspector
	for (const std::unique_ptr<Component>& component : selected->GetComponents())
	{
		ImGui::PushID(component.get());
		if (SpriteComponent* sprite = dynamic_cast<SpriteComponent*>(component.get()))
			DrawSprite(sprite);
		else if (CameraComponent* camera = dynamic_cast<CameraComponent*>(component.get()))
			DrawCamera(camera);
		else if (ColliderComponent* collider = dynamic_cast<ColliderComponent*>(component.get()))
			DrawCollider(collider);
		else
			ImGui::TextDisabled("%s", typeid(*component).name());
		ImGui::PopID();
	}
	ImGui::End();
}

void InspectorWindow::DrawTransform(Transform* transform)
{
	Vector3 position = transform->GetPosition();
	if (ImGui::DragFloat3("Position", &position.x))
		transform->SetPosition(position.x, position.y, position.z);
	Vector3 rotation = transform->GetRotation();
	if (ImGui::DragFloat3("Rotation", &rotation.x))
		transform->SetRotation(rotation.x, rotation.y, rotation.z);
	Vector3 scale = transform->GetScale();
	if (ImGui::DragFloat3("Scale", &scale.x, 0.01f))
		transform->SetScale(scale.x, scale.y, scale.z);
}

void InspectorWindow::DrawLocalTransform(SceneComponent* component)
{
	if (component == _manager->GetSelected()->GetRoot())
		return;
	ImGui::TextDisabled("Local Transform (relative to parent)");
	DrawTransform(component->GetTransform());
	ImGui::Separator();
}

void InspectorWindow::DrawSprite(SpriteComponent* sprite)
{
	if (!ImGui::CollapsingHeader("Sprite", ImGuiTreeNodeFlags_DefaultOpen))
		return;
	DrawLocalTransform(sprite);
	Vector2 size = sprite->GetSize();
	if (sprite->GetAnimation())
		ImGui::Text("Size %.0f x %.0f (animation frame)", size.x, size.y);
	else
		if (ImGui::DragFloat2("Size", &size.x))
			sprite->SetSize(size.x, size.y);
	const Vector2& startUV = sprite->GetStartUV();
	const Vector2& endUV   = sprite->GetEndUV();
	ImGui::Text("UV (%.2f, %.2f) ~ (%.2f, %.2f)", startUV.x, startUV.y, endUV.x, endUV.y);
}

void InspectorWindow::DrawCamera(CameraComponent* camera)
{
	if (!ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen))
		return;
	DrawLocalTransform(camera);
	float zoom = camera->GetZoom();
	if (ImGui::DragFloat("Zoom", &zoom, 0.01f, 0.1f, 10.0f))
		camera->SetZoom(zoom);
}

void InspectorWindow::DrawCollider(ColliderComponent* collider)
{
	if (!ImGui::CollapsingHeader("Collider", ImGuiTreeNodeFlags_DefaultOpen))
		return;
	DrawLocalTransform(collider);
	// Size Of Shape
	if (ColliderBox2D* box = dynamic_cast<ColliderBox2D*>(collider))
	{
		Vector2 size = box->GetSize();
		if (ImGui::DragFloat2("Size", &size.x))
			box->SetSize(size.x, size.y);
	}
	else if (ColliderCircle* circle = dynamic_cast<ColliderCircle*>(collider))
	{
		float radius = circle->GetRadius();
		if (ImGui::DragFloat("Radius", &radius, 0.5f))
			circle->SetRadius(radius);
	}
	// Profile Select (None = 모두 충돌)
	CollisionManager* collisionManager = _engine->GetCollisionManager();
	const CollisionProfile* profile = collider->GetProfile();
	if (ImGui::BeginCombo("Profile", profile ? profile->Name.c_str() : "None"))
	{
		if (ImGui::Selectable("None", !profile))
			collider->SetProfile(nullptr);
		for (const auto& [name, item] : collisionManager->GetProfiles())
			if (ImGui::Selectable(name.c_str(), profile == &item))
				collider->SetProfile(collisionManager->FindProfile(name));
		ImGui::EndCombo();
	}
	ImGui::Text("Colliding %s", collider->IsColliding() ? "Yes" : "No");
}
