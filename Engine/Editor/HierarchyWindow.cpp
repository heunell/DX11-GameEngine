#include "HierarchyWindow.h"
#include "ImGuiManager.h"
#include "../Core/Engine.h"
#include "imgui/imgui.h"

void HierarchyWindow::Draw()
{
	if (!ImGui::Begin(_name.c_str(), &_isOpen))
	{
		ImGui::End();
		return;
	}
	Scene* scene = _engine->GetSceneManager()->GetScene();
	GameObject* selected = _manager->GetSelected();
	for (const std::unique_ptr<GameObject>& object : scene->GetObjects())
	{
		GameObject* raw = object.get();
		ImGui::PushID(raw);
		if (ImGui::Selectable(raw->GetName().c_str(), raw == selected))
			_manager->SetSelected(raw);
		ImGui::PopID();
	}
	ImGui::End();
}
