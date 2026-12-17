#include "EditorWindow.h"

const std::string& EditorWindow::GetName() const
{
    return _name;
}

bool* EditorWindow::GetOpenFlag()
{
    return &_isOpen;
}

bool EditorWindow::IsOpen() const
{
    return _isOpen;
}
