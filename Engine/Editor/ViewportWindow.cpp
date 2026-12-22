#include "ViewportWindow.h"
#include "../Core/Engine.h"
#include "../Core/Log.h"
#include "imgui/imgui.h"

void ViewportWindow::Draw()
{
	if (!ImGui::Begin(_name.c_str(), &_isOpen))
	{
		ImGui::End();
		return;
	}
	RenderTarget* target = _engine->GetViewportTarget();
	ImVec2 size = ImGui::GetContentRegionAvail();
	int width = (int)size.x;
	int height = (int)size.y;
	if (width > 0 && height > 0 && (width != (int)target->GetWidth() || height != (int)target->GetHeight()))
	{
		if (!target->Initialize(_engine->GetDevice()->GetDevice(), width, height))
			Log::Error("Viewport Target Resize Failed");
	}
	ImVec2 position = ImGui::GetCursorScreenPos();
	_engine->GetInputManager()->SetViewArea(position.x, position.y, (float)target->GetWidth(), (float)target->GetHeight());
	ImGui::Image((ImTextureID)target->GetSRV(), ImVec2((float)target->GetWidth(), (float)target->GetHeight()));
	bool play = _engine->GetPlayState() == ePlayState::Play;
	_engine->GetInputManager()->SetInputEnable(play && ImGui::IsWindowFocused(), play && ImGui::IsItemHovered());
	ImGui::End();
}
