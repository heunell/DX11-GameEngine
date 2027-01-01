#pragma once
#include "World/SceneMode.h"

class TestSceneMode : public SceneMode
{
public:
	bool LoadResource() override;
	void Update(float deltaTime) override;
};

