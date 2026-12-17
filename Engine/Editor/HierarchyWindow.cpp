#include "HierarchyWindow.h"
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
	bool selectedFound = false;
	for (const std::unique_ptr<GameObject>& object : scene->GetObjects())
	{
		GameObject* raw = object.get();
		ImGui::PushID(raw);
		if (ImGui::Selectable(raw->GetName().c_str(), raw == _selected))
			_selected = raw;
		ImGui::PopID();
		if (raw == _selected)
			selectedFound = true;
	}
	if (!selectedFound)
		_selected = nullptr;
	ImGui::End();
}
