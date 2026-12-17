#include "InspectorWindow.h"
#include "ImGuiManager.h"
#include "../Object/GameObject.h"
#include "imgui/imgui.h"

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
	ImGui::End();
}
