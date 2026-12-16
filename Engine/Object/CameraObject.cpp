#include "CameraObject.h"

bool CameraObject::Initialize()
{
    _camera = CreateComponent<CameraComponent>(); // 첫 SceneComponent -> Root
    return true;
}

CameraComponent* CameraObject::GetCamera() const
{
    return _camera;
}
