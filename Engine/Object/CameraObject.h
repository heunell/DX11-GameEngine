#pragma once
#include "GameObject.h"
#include "../Component/CameraComponent.h"

class CameraObject : public GameObject
{
private:
	CameraComponent* _camera = nullptr;

public:
	bool Initialize() override;
	CameraComponent* GetCamera() const;
};

