#pragma once
#include "../Core/GameInfo.h"

class InputManager
{
public:
    InputManager()  = default;
    ~InputManager() = default;
    InputManager(const InputManager&)              = delete;
    InputManager(InputManager&&)                   = delete;
    InputManager& operator = (const InputManager&) = delete;
    InputManager& operator = (InputManager&&)      = delete;

private:
    HWND _hWnd = nullptr;
    float _width = 0.0f;
    float _height = 0.0f;

    bool _prevKeys[256] = {};
    bool _currKeys[256] = {};

    //DirectX::XMFLOAT2 _mousePos = {};
    Vector2 _mousePos;

public:
    void Initialize(HWND hWnd, unsigned int width, unsigned int height);
    void Update();

    bool GetKey(int keyCode)     const { return _currKeys[keyCode]; }
    bool GetKeyDown(int keyCode) const { return _currKeys[keyCode] && !_prevKeys[keyCode]; }
    bool GetKeyUp(int keyCode)   const { return !_currKeys[keyCode] && _prevKeys[keyCode]; }

    //const DirectX::XMFLOAT2& GetMousePos() const { return _mousePos; }
    const Vector2& GetMousePos() const { return _mousePos; }
};