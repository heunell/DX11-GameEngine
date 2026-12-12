#pragma once
#include "Scene.h"

class SceneManager
{
public:
	SceneManager()  = default;
	~SceneManager() = default;
	SceneManager(const SceneManager&)              = delete;
	SceneManager(SceneManager&&)	               = delete;
	SceneManager& operator = (const SceneManager&) = delete;
	SceneManager& operator = (SceneManager&&)	   = delete;

private:
	std::unique_ptr<Scene> _scene = nullptr; // 현재 장면

public:
	bool Initialize(unsigned int width, unsigned int height);
	void Update(float deltaTime);

	Scene* GetScene() const;

public:
	template<typename T>
	bool CreateSceneMode(Engine* engine)
	{
		return _scene->CreateSceneMode<T>(engine);
	}
};

