#pragma once
#include "../Component/CameraComponent.h"

class CameraManager
{
public:
	CameraManager()  = default;
	~CameraManager() = default;
	CameraManager(const CameraManager&)              = delete;
	CameraManager(CameraManager&&)		             = delete;
	CameraManager& operator = (const CameraManager&) = delete;
	CameraManager& operator = (CameraManager&&)		 = delete;

private:
	std::unique_ptr<CameraComponent> _defaultCamera = nullptr;
	CameraComponent*                 _currentCamera = nullptr;
	CameraComponent*                 _keepCamera    = nullptr;

public:
	bool Initialize(unsigned int width, unsigned int height);
	CameraComponent* GetCurrentCamera() const;
	void SetCurrentCamera(CameraComponent* camera);
	void KeepCamera();
	void ReturnCamera();
	void RemoveCamera(const Component* component);
};