#include "HierarchyWindow.h"
#include "ImGuiManager.h"
#include "../Core/Engine.h"
#include "imgui/imgui.h"

void HierarchyWindow::CreateObject(Scene *scene)
{
	GameObject* object = scene->CreateGameObject<GameObject>("GameObject");
	if(!object)
		return;
	object->CreateComponent<SceneComponent>();
	Vector3 position = _engine->GetEditorCamera()->GetTransform()->GetPosition();
	object->GetTransform()->SetPosition(position.x, position.y);
	_manager->SetSelected(object);
}

void HierarchyWindow::Draw()
{
	if (!ImGui::Begin(_name.c_str(), &_isOpen))
	{
		ImGui::End();
		return;
	}
	
	Scene* scene = _engine->GetSceneManager()->GetScene();
	
	for(const std::unique_ptr<GameObject>& object : scene->GetObjects())
	{
		GameObject* raw = object.get();
		ImGui::PushID(raw);
		if(ImGui::Selectable(raw->GetName().c_str(), raw == _manager->GetSelected()))
			_manager->SetSelected(raw);
		if(ImGui::BeginPopupContextItem("Object"))
		{
			_manager->SetSelected(raw);
			if(ImGui::MenuItem("Delete", "Del"))
				_manager->DeleteSelected();
			ImGui::EndPopup();
		}
		ImGui::PopID();
	}

	if(ImGui::BeginPopupContextWindow("Create", ImGuiPopupFlags_NoOpenOverItems))
	{
		if (ImGui::MenuItem("Create Object"))
			CreateObject(scene);
		ImGui::EndPopup();
	}
	if (ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Delete))
		_manager->DeleteSelected();

	ImGui::End();
}
