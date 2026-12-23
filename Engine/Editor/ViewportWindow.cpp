#include "ViewportWindow.h"
#include "../Core/Engine.h"
#include "../Core/Log.h"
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
		MoveCamera(hovered);
	ImGui::End();
}
