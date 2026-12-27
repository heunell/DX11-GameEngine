#include "ImGuiManager.h"
#include "ConsoleWindow.h"
#include "HierarchyWindow.h"
#include "InspectorWindow.h"
#include "ViewportWindow.h"
#include "../Core/Engine.h"
#include "../Core/Log.h"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_win32.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_internal.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

ImGuiManager::~ImGuiManager()
{
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}

void ImGuiManager::ValidateSelection()
{
    if (!_selected)
        return;
    for (const std::unique_ptr<GameObject>& object : _engine->GetSceneManager()->GetScene()->GetObjects())
    {
        if (object.get() == _selected)
            return;
    }
    _selected = nullptr;
}

void ImGuiManager::DrawToolbar()
{
    ImGuiStyle& style = ImGui::GetStyle();
    ImVec2 button = ImVec2(60.0f, 0.0f);
    float height = ImGui::GetFrameHeight() + style.WindowPadding.y * 2.0f;
    if (ImGui::BeginViewportSideBar("Toolbar", nullptr, ImGuiDir_Up, height, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoSavedSettings))
    {
        float width = button.x * 3.0f + style.ItemSpacing.x * 2.0f;
        ImGui::SetCursorPosX((ImGui::GetWindowWidth() - width) * 0.5f);

        ePlayState state = _engine->GetPlayState();
        ImGui::BeginDisabled(state == ePlayState::Play);
        if (ImGui::Button("Play", button))
        {
            _engine->SetPlayState(ePlayState::Play);
            ImGui::SetWindowFocus("Viewport");
        }
        ImGui::EndDisabled();

        ImGui::SameLine();
        ImGui::BeginDisabled(state != ePlayState::Play);
        if (ImGui::Button("Pause", button))
            _engine->SetPlayState(ePlayState::Pause);
        ImGui::EndDisabled();

        ImGui::SameLine();
        ImGui::BeginDisabled(state == ePlayState::Stop);
        if (ImGui::Button("Stop", button))
        {
            _engine->SetPlayState(ePlayState::Stop);
            _selected = nullptr;
            if (!_engine->GetSceneManager()->RestartScene())
                Log::Error("Scene Restart Failed");
        }
        ImGui::EndDisabled();

        int count = (int)_engine->GetSceneManager()->GetScene()->GetObjects().size();
        ImGui::SameLine(ImGui::GetWindowWidth() - 180.0f);
        ImGui::Text("FPS %.0f | Objects %d", ImGui::GetIO().Framerate, count);
    }
    ImGui::End();
}

GameObject* ImGuiManager::GetSelected() const
{
    return _selected;
}

void ImGuiManager::SetSelected(GameObject* object)
{
    _selected = object;
}

void ImGuiManager::DeleteSelected()
{
    if(!_selected)
        return;
    _selected->Destroy();
    _selected = nullptr;
}

bool ImGuiManager::Initialize(Engine* engine)
{
    _engine = engine;
    _engine->SetPlayState(ePlayState::Stop);
    _engine->GetEditorCamera()->Initialize(_engine->GetWidth(), _engine->GetHeight());
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigWindowsMoveFromTitleBarOnly = true;
    ImGui::StyleColorsDark();
    if (!ImGui_ImplWin32_Init(engine->GetHWnd()))
        return false;
    if (!ImGui_ImplDX11_Init(engine->GetDevice()->GetDevice(),engine->GetDevice()->GetContext()))
        return false;
    _windows.push_back(std::make_unique<ViewportWindow> (engine, this));
    _windows.push_back(std::make_unique<HierarchyWindow>(engine, this));
    _windows.push_back(std::make_unique<InspectorWindow>(engine, this));
    _windows.push_back(std::make_unique<ConsoleWindow>());
    return true;
}

void ImGuiManager::Update()
{
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();
    ValidateSelection();
    _engine->GetInputManager()->SetInputEnable(false, false);
    if(ImGui::BeginMainMenuBar())
    {
        if(ImGui::BeginMenu("Window"))
        {
            for (auto& window : _windows)
                ImGui::MenuItem(window->GetName().c_str(), nullptr, window->GetOpenFlag());
            ImGui::Separator();
            ImGui::MenuItem("ImGui Demo", nullptr, &_showDemo);
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
    DrawToolbar();
    ImGui::DockSpaceOverViewport();
    for (auto& window : _windows)
    {
        if (window->IsOpen())
            window->Draw();
    }
    if(_showDemo)
        ImGui::ShowDemoWindow(&_showDemo);
    ImGui::Render(); // 그릴 데이터 확정 (화면에 그리는 건 Render 에서)
}

void ImGuiManager::Render()
{
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}

bool ImGuiManager::WndProcHandler(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    return ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam);
}
