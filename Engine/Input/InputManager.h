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
    HWND _hWnd    = nullptr;
    float _left   = 0.0f;
    float _top    = 0.0f;
    float _width  = 0.0f;
    float _height = 0.0f;

    bool _keyboardEnable = true;
    bool _mouseEnable    = true;
    bool _prevKeys[256]  = {};
    bool _currKeys[256]  = {};

    Vector2 _mousePos;

public:
    void Initialize(HWND hWnd, unsigned int width, unsigned int height);
    void Update();
    void SetViewArea(float left, float top, float width, float height);
    void SetInputEnable(bool keyboard, bool mouse);

    bool GetKey(int keyCode)     const { return _currKeys[keyCode]; }
    bool GetKeyDown(int keyCode) const { return _currKeys[keyCode] && !_prevKeys[keyCode]; }
    bool GetKeyUp(int keyCode)   const { return !_currKeys[keyCode] && _prevKeys[keyCode]; }

    const Vector2& GetMousePos() const { return _mousePos; }
};