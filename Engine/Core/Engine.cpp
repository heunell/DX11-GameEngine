#include "Engine.h"
#include "Log.h"
#include <objbase.h>

bool Engine::_isRun   = false;
bool Engine::_isClose = false;
unsigned int Engine::_resizeWidth  = 0;
unsigned int Engine::_resizeHeight = 0;

bool Engine::Initialize(HINSTANCE hInst, const wchar_t* title, unsigned int width, unsigned int height)
{
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    _hInst  = hInst;
    _width  = width;
    _height = height;

    wcscpy_s(_className, title);
    wcscpy_s(_titleName, title);

    _pathManager = std::make_unique<PathManager>();
    if (!_pathManager->Initialize())
        return false;

    RegisterWindowClass();
    if (!CreateMainWindow())
        return false;

    _device = std::make_unique<Device>();
    if (!_device->Initialize(_hWnd, _width, _height))
        return false;

    _timer = std::make_unique<Timer>();
    _timer->Initialize();

    _inputManager = std::make_unique<InputManager>();
    _inputManager->Initialize(_hWnd, _width, _height);

    // SceneManager
    _sceneManager = std::make_unique<SceneManager>();
    if (!_sceneManager->Initialize(_width, _height))
        return false;

    // CollisionManager
    _collisionManager = std::make_unique<CollisionManager>();

    // ResourceManager Initialize (기본 Mesh, Shader, Sampler)
    _resourceManager = std::make_unique<ResourceManager>();
    if (!_resourceManager->Initialize(_device->GetDevice(), _pathManager.get()))
        return false;

    // RenderManager Initialize (상수버퍼, 렌더 레이어)
    _renderManager = std::make_unique<RenderManager>();
    if (!_renderManager->Initialize(_device->GetDevice(), _resourceManager.get()))
        return false;

    // Viewport RenderTarget
    _viewportTarget = std::make_unique<RenderTarget>();
    if (!_viewportTarget->Initialize(_device->GetDevice(), _width, _height))
        return false;

    // ImGuiManager Initialize (에디터 UI)
    _imGuiManager = std::make_unique<ImGuiManager>();
    if (!_imGuiManager->Initialize(this))
        return false;

    Log::Info("Engine Initialized");
    _isRun = true;
    return true;
}

int Engine::Run()
{
    MSG msg = {};

    while (_isRun)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            if (_isClose)
            {
                _isClose = false;
                if(_imGuiManager->CheckSave())
                {
                    DestroyWindow(_hWnd);
                    continue;
                }
            }
            if (_resizeWidth != 0 && _resizeHeight != 0)
            {
                if (!_device->Resize(_resizeWidth, _resizeHeight))
                    Log::Error("Back Buffer Resize Failed");
                _width        = _resizeWidth;
                _height       = _resizeHeight;
                _resizeWidth  = 0;
                _resizeHeight = 0;
            }
            Logic();
        }
    }

    return (int)msg.wParam;
}

void Engine::RegisterWindowClass()
{
    WNDCLASSEXW wcex   = {};
    wcex.cbSize        = sizeof(WNDCLASSEXW);
    wcex.style         = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc   = WndProc;
    wcex.cbClsExtra    = 0;
    wcex.cbWndExtra    = 0;
    wcex.hInstance     = _hInst;
    wcex.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wcex.lpszMenuName  = nullptr;
    wcex.lpszClassName = _className;

    RegisterClassExW(&wcex);
}

bool Engine::CreateMainWindow()
{
    RECT rc = { 0, 0, (LONG)_width, (LONG)_height };
    AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);
    _hWnd = CreateWindowW(
        _className,
        _titleName,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        0,
        rc.right - rc.left,
        rc.bottom - rc.top,
        nullptr,
        nullptr,
        _hInst,
        nullptr);
    if (!_hWnd)
        return false;

    ShowWindow(_hWnd, SW_SHOW);
    UpdateWindow(_hWnd);

    return true;
}

void Engine::Logic()
{
    _timer->Update();
    _inputManager->Update();
    _imGuiManager->Update();
    float dt = _playState == ePlayState::Play ? _timer->GetDeltaTime() : 0.0f;

    if(_sceneManager->Update(dt))
        return;

    Render();
}

void Engine::Render()
{
    ID3D11DeviceContext* context = _device->GetContext();

    _viewportTarget->Bind(context);

    _viewportTarget->Clear(context, _clearColor);

    _resourceManager->SetSampler(_device->GetContext(), "PointClamp", 0);

    Scene* scene = _sceneManager->GetScene();

    CameraComponent* camera = scene->GetCameraManager()->GetCurrentCamera();
    
    if (_playState == ePlayState::Stop)
        camera = &_editorCamera;

    camera->SetSize(_viewportTarget->GetWidth(), _viewportTarget->GetHeight());

    _renderManager->Render(context, scene->GetObjects(), *camera);

    _device->BindBackBuffer();

    _device->ClearBackBuffer(_clearColor);

    _imGuiManager->Render();

    _device->Present();
}

LRESULT Engine::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (ImGuiManager::WndProcHandler(hWnd, message, wParam, lParam))
        return true;

    switch (message)
    {
    case WM_SIZE:
        if (wParam != SIZE_MINIMIZED)
        {
            _resizeWidth  = LOWORD(lParam);
            _resizeHeight = HIWORD(lParam);
        }
        break;
    case WM_CLOSE:
        _isClose = true;
        break;
    case WM_DESTROY:
        _isRun = false;
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }

    return 0;
}
