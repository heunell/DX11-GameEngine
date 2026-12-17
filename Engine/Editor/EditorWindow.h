#pragma once
#include <string>

class EditorWindow
{
public:
	EditorWindow(const std::string& name) : _name(name) {}
	virtual ~EditorWindow() = default;

protected:
	std::string _name;
	bool _isOpen = true;

public:
	const std::string& GetName() const;
	bool* GetOpenFlag();
	bool  IsOpen() const;

public:
	virtual void Draw() = 0;
};

