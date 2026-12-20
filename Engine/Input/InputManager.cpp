#include "InputManager.h"

void InputManager::Initialize(HWND hWnd, unsigned int width, unsigned int height)
{
	_hWnd   = hWnd;
	_width  = (float)width;
	_height = (float)height;
}

void InputManager::Update()
{
	// 이전 프레임 상태를 먼저 보관 (GetKeyDown / Up 이 "이전 vs 현재"를 비교하기 때문)
	memcpy(_prevKeys, _currKeys, sizeof(_currKeys));

	// 마우스 : 화면좌표 > 클라이언트 좌표 > 엔진 좌표 (중앙 원점 ,Y 위)
	POINT point;
	GetCursorPos(&point);
	ScreenToClient(_hWnd, &point);
	_mousePos = Vector2(point.x - _left - _width * 0.5f, _top + _height * 0.5f - point.y);

	// 이 창이 포커스가 아니면 전부 "안 눌림" (GetAsyncKeyState 는 다른 창에서도 읽히니까)
	if (GetForegroundWindow() != _hWnd)
	{
		memset(_currKeys, 0, sizeof(_currKeys));
		return;
	}

	// 키보드와 마우스 버튼은 같은 방식 (VK_LBUTTON도 키 코드)
	for (int i = 0; i < 256; ++i)
	{
		bool isMouseButton = (i == VK_LBUTTON || i == VK_RBUTTON || i == VK_MBUTTON || i == VK_XBUTTON1 || i == VK_XBUTTON2);
		bool isEnable      = isMouseButton ? _mouseEnable : _keyboardEnable;
		_currKeys[i] = isEnable && (GetAsyncKeyState(i) & 0x8000) != 0;
	}
}

void InputManager::SetViewArea(float left, float top, float width, float height)
{
	_left = left;
	_top = top;
	_width = width;
	_height = height;
}

void InputManager::SetInputEnable(bool keyboard, bool mouse)
{
	_keyboardEnable = keyboard;
	_mouseEnable = mouse;
}
