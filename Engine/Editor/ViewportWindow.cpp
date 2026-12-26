#include "ViewportWindow.h"
#include "ImGuiManager.h"
#include "../Core/Engine.h"
#include "../Core/Log.h"
#include "../Component/SpriteComponent.h"
#include "imgui/imgui.h"

void ViewportWindow::MoveCamera(bool hovered)
{
	CameraComponent* camera    = _engine->GetEditorCamera();
	Transform*       transform = camera->GetTransform();
	ImGuiIO&		 io		   = ImGui::GetIO();

	if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Right))
		_isDrag = true;
	if (!ImGui::IsMouseDown(ImGuiMouseButton_Right))
		_isDrag = false;
	if (_isDrag)
	{
		Vector3 position = transform->GetPosition();
		float zoom = camera->GetZoom();
		transform->SetPosition(position.x - io.MouseDelta.x / zoom, position.y + io.MouseDelta.y / zoom, position.z);
	}
	if (hovered && io.MouseWheel != 0.0f)
	{
		Vector2 mouse    = _engine->GetInputManager()->GetMousePos();
		Vector2 before   = camera->ScreenToWorld(mouse);
		camera->SetZoom(std::clamp(camera->GetZoom() * powf(1.1f, io.MouseWheel), 0.1f, 10.0f));
		Vector2 after    = camera->ScreenToWorld(mouse);
		Vector3 position = transform->GetPosition();
		transform->SetPosition(position.x + before.x - after.x, position.y + before.y - after.y, position.z);
	}
}

void ViewportWindow::EditObject(bool hovered, const Vector2 &center)
{
	CameraComponent* camera    = _engine->GetEditorCamera();
	Vector2          mouse     = _engine->GetInputManager()->GetMousePos();
	GameObject*      selected  = _manager->GetSelected();
	Transform*       transform = selected ? selected->GetTransform() : nullptr;

	if(ImGui::IsWindowFocused())
	{
		if(ImGui::IsKeyPressed(ImGuiKey_W))
			_gizmo.SetType(eGizmoType::Move);
		if(ImGui::IsKeyPressed(ImGuiKey_E))
			_gizmo.SetType(eGizmoType::Rotate);
		if(ImGui::IsKeyPressed(ImGuiKey_R))
			_gizmo.SetType(eGizmoType::Scale);
		if(transform && ImGui::IsKeyPressed(ImGuiKey_F))
		{
			Vector3 position = transform->GetPosition();
			camera->GetTransform()->SetPosition(position.x, position.y, camera->GetTransform()->GetPosition().z);
		}
	}

	if(selected && ImGui::IsWindowFocused() && ImGui::IsKeyPressed(ImGuiKey_Delete))
	{
		_manager->DeleteSelected();
		return;
	}

	bool isGizmo = transform && _gizmo.Update(transform, camera, mouse, hovered);
	if(hovered && !isGizmo && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
	{
		Scene* scene = _engine->GetSceneManager()->GetScene();
		selected = _engine->GetRenderManager()->Pick(scene->GetObjects(), camera->ScreenToWorld(mouse));
		transform = selected ? selected->GetTransform() : nullptr;
		_manager->SetSelected(selected);
	}

	if(!transform)
		return;
	
	DrawOutline(selected, center);
	_gizmo.Draw(transform, camera, center);
}

void ViewportWindow::DrawOutline(GameObject *object, const Vector2 &center)
{
	CameraComponent* camera    = _engine->GetEditorCamera();
	Vector3          corner[4] = { Vector3(-0.5f,  0.5f,  0.0f), 
		                           Vector3( 0.5f,  0.5f,  0.0f), 
								   Vector3( 0.5f, -0.5f,  0.0f), 
								   Vector3(-0.5f, -0.5f,  0.0f) };
	for(const auto& component : object->GetComponents())
	{
		SpriteComponent* sprite = dynamic_cast<SpriteComponent*>(component.get());
		if(!sprite)
			continue;
		ImVec2 point[4];
		for(int i = 0; i < 4; ++i)
		{
			Vector3 world  = corner[i].TransformCoord(sprite->GetRenderMatrix());
			Vector2 screen = camera->WorldToScreen(Vector2(world.x, world.y));
			point[i] = ImVec2(center.x + screen.x, center.y - screen.y); 
		}
		ImGui::GetWindowDrawList()->AddQuad(point[0], point[1], point[2], point[3], IM_COL32(255, 160, 0, 255), 2.0f);
	}
}

void ViewportWindow::Draw()
{
	if (!ImGui::Begin(_name.c_str(), &_isOpen))
	{
		ImGui::End();
		return;
	}
	RenderTarget* target = _engine->GetViewportTarget();
	ImVec2        size   = ImGui::GetContentRegionAvail();
	int width  = (int)size.x;
	int height = (int)size.y;
	if (width > 0 && height > 0 && (width != (int)target->GetWidth() || height != (int)target->GetHeight()))
	{
		if (!target->Initialize(_engine->GetDevice()->GetDevice(), width, height))
			Log::Error("Viewport Target Resize Failed");
	}
	ImVec2 position = ImGui::GetCursorScreenPos();
	_engine->GetInputManager()->SetViewArea(position.x, position.y, (float)target->GetWidth(), (float)target->GetHeight());
	ImGui::Image((ImTextureID)target->GetSRV(), ImVec2((float)target->GetWidth(), (float)target->GetHeight()));
	bool hovered = ImGui::IsItemHovered();
	bool play    = _engine->GetPlayState() == ePlayState::Play;
	_engine->GetInputManager()->SetInputEnable(play && ImGui::IsWindowFocused(), play && ImGui::IsItemHovered());
	if (_engine->GetPlayState() == ePlayState::Stop)
	{
		Vector2 center(position.x + target->GetWidth() * 0.5f, position.y + target->GetHeight() * 0.5f);
		MoveCamera(hovered);
		EditObject(hovered, center);
	}
	ImGui::End();
}
