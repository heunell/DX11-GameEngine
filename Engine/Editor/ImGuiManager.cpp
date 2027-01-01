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
        std::string sceneName = _engine->GetSceneManager()->GetScenePath().stem().string();
        ImGui::AlignTextToFramePadding();
        ImGui::Text("Scene : %s", sceneName.empty() ? "New" : sceneName.c_str());
        ImGui::SameLine((ImGui::GetWindowWidth() - width) * 0.5f);

        ePlayState state = _engine->GetPlayState();
        ImGui::BeginDisabled(state == ePlayState::Play);
        if(ImGui::Button("Play", button))
        {
            if(state == ePlayState::Stop)
                _engine->GetSceneManager()->KeepScene();
            _engine->SetPlayState(ePlayState::Play);
            ImGui::SetWindowFocus("Viewport");
        }
        ImGui::EndDisabled();

        ImGui::SameLine();
        ImGui::BeginDisabled(state != ePlayState::Play);
        if(ImGui::Button("Pause", button))
            _engine->SetPlayState(ePlayState::Pause);
        ImGui::EndDisabled();

        ImGui::SameLine();
        ImGui::BeginDisabled(state == ePlayState::Stop);
        if(ImGui::Button("Stop", button))
        {
            _engine->SetPlayState(ePlayState::Stop);
            _selected = nullptr;
            if(!_engine->GetSceneManager()->ReturnScene())
                Log::Error("Scene Return Failed");
        }
        ImGui::EndDisabled();

        int count = (int)_engine->GetSceneManager()->GetScene()->GetObjects().size();
        ImGui::SameLine(ImGui::GetWindowWidth() - 180.0f);
        ImGui::Text("FPS %.0f | Objects %d", ImGui::GetIO().Framerate, count);
    }
    ImGui::End();
}

void ImGuiManager::DrawFileMenu()
{
    if(!ImGui::BeginMenu("File"))
        return;
    std::filesystem::path folder = _engine->GetPathManager()->FindPath(SCENE_PATH);
    std::filesystem::path scenePath = _engine->GetSceneManager()->GetScenePath();
    bool isStop = _engine->GetPlayState() == ePlayState::Stop;

    if(ImGui::MenuItem("New", nullptr, false, isStop))
        OpenScene("");
    if(ImGui::BeginMenu("Open", isStop && std::filesystem::exists(folder)))
    {
        for(const auto& entry : std::filesystem::directory_iterator(folder))
            if(entry.path().extension() == ".scene" && ImGui::MenuItem(entry.path().stem().string().c_str()))
                OpenScene(entry.path());
        ImGui::EndMenu();
    }
    ImGui::Separator();
    if(ImGui::MenuItem("Save", "Ctrl + S", false, !scenePath.empty()))
        SaveScene(scenePath);
    if(ImGui::BeginMenu("Save As"))
    {
        ImGui::InputText("Name", _sceneName, sizeof(_sceneName));
        if(ImGui::Button("Save") && _sceneName[0])
        {
            SaveScene(folder / (std::string(_sceneName) + ".scene"));
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndMenu();
    }
    ImGui::EndMenu();
}

void ImGuiManager::OpenScene(const std::filesystem::path &scenePath)
{
    if(!CheckSave())
        return;
    _selected = nullptr;
    if(!_engine->GetSceneManager()->OpenScene(scenePath))
        Log::Error("Scene Open Failed");
}

bool ImGuiManager::SaveScene(const std::filesystem::path &scenePath)
{
    if(!_engine->GetSceneManager()->SaveScene(scenePath))
    {
        Log::Error("Scene Save Failed. New scene needs File > Save As");
        return false;
    }
    Log::Info("Scene Saved : " + scenePath.string());
    return true;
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

bool ImGuiManager::CheckSave()
{
    if(_engine->GetSceneManager()->IsSaved())
        return true;
    int answer = MessageBoxW(_engine->GetHWnd(), L"Save changes to the scene?", L"Unsaved Changes", MB_YESNOCANCEL | MB_ICONWARNING);
    if(answer == IDYES)
        return SaveScene(_engine->GetSceneManager()->GetScenePath());
    return answer == IDNO;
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
        DrawFileMenu();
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
    if(ImGui::IsKeyChordPressed(ImGuiMod_Ctrl | ImGuiKey_S))
        SaveScene(_engine->GetSceneManager()->GetScenePath());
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
