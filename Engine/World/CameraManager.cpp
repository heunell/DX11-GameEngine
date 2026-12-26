#include "CameraManager.h"

bool CameraManager::Initialize(unsigned int width, unsigned int height)
{
    _defaultCamera = std::make_unique<CameraComponent>();
    _defaultCamera->Initialize(width, height);
    _currentCamera = _defaultCamera.get();
    return true;
}

CameraComponent* CameraManager::GetCurrentCamera() const
{
    return _currentCamera;
}

void CameraManager::SetCurrentCamera(CameraComponent* camera)
{
    _currentCamera = camera ? camera : _defaultCamera.get();
}

void CameraManager::KeepCamera()
{
    _keepCamera = _currentCamera;
}

void CameraManager::ReturnCamera()
{
    SetCurrentCamera(_keepCamera);
    _keepCamera = nullptr;
}

void CameraManager::RemoveCamera(const Component *component)
{
    if(_currentCamera == component)
        SetCurrentCamera(nullptr);
    if(_keepCamera == component)
        _keepCamera = nullptr;
}
