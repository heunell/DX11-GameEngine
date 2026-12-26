#pragma once
#include "World/SceneMode.h"

class TestSceneMode : public SceneMode
{
public:
	bool Initialize() override;
	void Update(float deltaTime) override;
};

