#include "CameraObject.h"

CameraObject::CameraObject(unsigned int width, unsigned int height)
{
    _camera = CreateComponent<CameraComponent>(); // 첫 SceneComponent -> Root
    _camera->Initialize(width, height);
}

CameraComponent* CameraObject::GetCamera() const
{
    return _camera;
}
