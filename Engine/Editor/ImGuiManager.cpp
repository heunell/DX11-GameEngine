#include "ImGuiManager.h"
#include "ConsoleWindow.h"
#include "HierarchyWindow.h"
#include "InspectorWindow.h"
#include "ViewportWindow.h"
#include "../Core/Engine.h"
#include "imgui/imgui.h"
#include "imgui/imgui_impl_win32.h"
#include "imgui/imgui_impl_dx11.h"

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

GameObject* ImGuiManager::GetSelected() const
{
    return _selected;
}

void ImGuiManager::SetSelected(GameObject* object)
{
    _selected = object;
}

bool ImGuiManager::Initialize(Engine* engine)
{
    _engine = engine;
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigWindowsMoveFromTitleBarOnly = true;
    ImGui::StyleColorsDark();
    if (!ImGui_ImplWin32_Init(engine->GetHWnd()))
        return false;
    if (!ImGui_ImplDX11_Init(engine->GetDevice()->GetDevice(),engine->GetDevice()->GetContext()))
        return false;
    _windows.push_back(std::make_unique<ViewportWindow>(engine));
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
    // 화면 전체를 Docking 영역으로 (가운데는 투명하게 비워 게임이 보이게)
    ImGui::DockSpaceOverViewport(0, nullptr, ImGuiDockNodeFlags_PassthruCentralNode);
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
