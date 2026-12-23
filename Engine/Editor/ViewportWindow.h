#pragma once
#include "EditorWindow.h"

class Engine;

class ViewportWindow : public EditorWindow
{
public:
	ViewportWindow(Engine* engine) : EditorWindow("Viewport"), _engine(engine) {}

private:
	Engine* _engine = nullptr;
	bool    _isDrag = false;

private:
	void MoveCamera(bool hovered);

public:
	void Draw() override;
};

