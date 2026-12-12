#pragma once
#include "../World/SceneMode.h"

class GameObject;
class CameraComponent;

class TestSceneMode : public SceneMode
{
private:
	GameObject*      _leftObj  = nullptr;
	GameObject*      _rightObj = nullptr;
	CameraComponent* _camera   = nullptr;

public:
	bool Initialize() override;
	void Update(float deltaTime) override;
};

