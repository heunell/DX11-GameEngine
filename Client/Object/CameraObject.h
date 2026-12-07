#pragma once
#include "GameObject.h"
#include "../Component/CameraComponent.h"

class CameraObject : public GameObject
{
private:
	CameraComponent* _camera = nullptr;

public:
	CameraObject(unsigned int width, unsigned int height);
	CameraComponent* GetCamera() const;
};

