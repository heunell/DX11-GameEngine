#include "InspectorWindow.h"
#include "ImGuiManager.h"
#include "../Object/GameObject.h"
#include "../Component/SpriteComponent.h"
#include "../Component/CameraComponent.h"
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
	for (const std::unique_ptr<Component>& component : selected->GetComponents())
	{
		ImGui::PushID(component.get());
		if (SpriteComponent* sprite = dynamic_cast<SpriteComponent*>(component.get()))
			DrawSprite(sprite);
		else if (CameraComponent* camera = dynamic_cast<CameraComponent*>(component.get()))
			DrawCamera(camera);
		else
			ImGui::TextDisabled("%s", typeid(*component).name());
		ImGui::PopID();
	}
	ImGui::End();
}

void InspectorWindow::DrawSprite(SpriteComponent* sprite)
{
	if (!ImGui::CollapsingHeader("Sprite", ImGuiTreeNodeFlags_DefaultOpen))
		return;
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
	float zoom = camera->GetZoom();
	if (ImGui::DragFloat("Zoom", &zoom, 0.01f, 0.1f, 10.0f))
		camera->SetZoom(zoom);
}
