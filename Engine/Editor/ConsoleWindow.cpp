#include "ConsoleWindow.h"
#include "../Core/Log.h"
#include "imgui/imgui.h"

void ConsoleWindow::Draw()
{
	if (!ImGui::Begin(_name.c_str(), &_isOpen))
	{
		ImGui::End();
		return;
	}

	if (ImGui::Button("Clear"))
		Log::Clear();

	ImGui::Separator();
	ImGui::BeginChild("LogList");
	for (const LogEntry& entry : Log::GetEntries())
	{
		ImVec4 color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f);
		if (entry.Level == eLogLevel::Warning)
			color = ImVec4(1.0f, 0.8f, 0.2f, 1.0f);
		else if (entry.Level == eLogLevel::Error || entry.Level == eLogLevel::Fatal)
			color = ImVec4(1.0f, 0.3f, 0.3f, 1.0f);
		ImGui::TextColored(color, "%s", entry.Message.c_str());
	}
	if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
		ImGui::SetScrollHereY(1.0f);
	ImGui::EndChild();
	ImGui::End();
}
