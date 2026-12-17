#pragma once
#include "EditorWindow.h"

class ConsoleWindow : public EditorWindow
{
public:
	ConsoleWindow() : EditorWindow("Console") {}

public:
	void Draw() override;
};

