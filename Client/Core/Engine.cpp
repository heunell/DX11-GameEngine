#include "Engine.h"
#include <objbase.h>
#include "../Component/SpriteComponent.h"

bool Engine::Initialize(HINSTANCE hInst, const wchar_t* title, unsigned int width, unsigned int height)
{
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);

    _hInst  = hInst;
    _width  = width;
    _height = height;

    wcscpy_s(_className, title);
    wcscpy_s(_titleName, title);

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

    // ResourceManager Initialize ( 기본 Quad, ColorShader 로드 )
    _resourceManager = std::make_unique<ResourceManager>();
    if (!_resourceManager->Initialize(_device->GetDevice()))
        return false;

    // RenderManager Initialize ( 상수버퍼 및 투영 행렬 세팅 )
    _renderManager = std::make_unique<RenderManager>();
    if (!_renderManager->Initialize(_device->GetDevice(), _width, _height))
        return false;

    // TEST GameObject 2개 생성
    auto leftObj = std::make_unique<GameObject>();
    auto* leftSprite = leftObj->CreateComponent<SpriteComponent>();   // 첫 SceneComponent → 루트
    leftSprite->SetMesh(_resourceManager->GetMesh("Quad"));
    leftSprite->SetShader(_resourceManager->GetShader("ColorShader"));
    leftSprite->SetSize(200.0f, 200.0f);                              // 기존 scale 200 → 크기로 이동
    leftObj->GetTransform()->SetPosition(-250.0f, 0.0f, 0.0f);
    _objects.push_back(std::move(leftObj));

    auto rightObj = std::make_unique<GameObject>(); 
    auto* rightSprite = rightObj->CreateComponent<SpriteComponent>();
    rightSprite->SetMesh(_resourceManager->GetMesh("Quad"));
    rightSprite->SetShader(_resourceManager->GetShader("ColorShader"));
    rightSprite->SetSize(150.0f, 150.0f);
    rightObj->GetTransform()->SetPosition(250.0f, 0.0f, 0.0f);
    _objects.push_back(std::move(rightObj));

    if (!_resourceManager->LoadTexture(_device->GetDevice(), "Test", L"../Resources/image.png"))
        return false;

    auto texture = _resourceManager->GetTexture("Test");

    auto spriteObj = std::make_unique<GameObject>();
    auto* sprite = spriteObj->CreateComponent<SpriteComponent>();
    sprite->SetMesh(_resourceManager->GetMesh("SpriteQuad"));
    sprite->SetShader(_resourceManager->GetShader("SpriteShader"));
    sprite->SetTexture(texture);                          // 크기 = 텍스처 크기
    //spriteObj->GetTransform()->SetScale(4.0f, 4.0f);    // 4배 확대
    _objects.push_back(std::move(spriteObj));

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
    float dt = _timer->GetDeltaTime();

    // 각 오브젝트 회전 업데이트
    if (_objects.size() >= 2)
    {
        auto rot0 = _objects[0]->GetTransform()->GetRotation();
        //_objects[0]->GetTransform()->SetRotation(rot0.x, rot0.y, rot0.z + 1.5f * dt);
        _objects[0]->GetTransform()->SetRotation(rot0.x, rot0.y, rot0.z + 90.0f * dt);

        auto rot1 = _objects[1]->GetTransform()->GetRotation();
        //_objects[1]->GetTransform()->SetRotation(rot1.x, rot1.y, rot1.z - 2.5f * dt);
        _objects[1]->GetTransform()->SetRotation(rot1.x, rot1.y, rot1.z - 150.0f * dt);

        float direction = 0.0f;
        if (_inputManager->GetKey('A')) 
            direction -= 1.0f;
        if (_inputManager->GetKey('D')) 
            direction += 1.0f;
        if (_inputManager->GetKey(VK_LBUTTON))
        {
            auto mouse = _inputManager->GetMousePos();
            _objects[1]->GetTransform()->SetPosition(mouse.x, mouse.y);
        }

        auto* transform = _objects[0]->GetTransform();
        auto  pos       = transform->GetPosition();
        transform->SetPosition(pos.x + direction * 300.0f * dt, pos.y, pos.z);
    }

    for (auto& obj : _objects)
        obj->Update(dt);

    Render();
}

void Engine::Render()
{
    _device->ClearBackBuffer(_clearColor);

    _resourceManager->SetSampler(_device->GetContext(), "PointClamp", 0);

    _renderManager->Render(_device->GetContext(), _objects);

    _device->Present();
}

LRESULT Engine::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_DESTROY:
        _isRun = false;
        PostQuitMessage(0);
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }

    return 0;
}
