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
	std::unique_ptr<Scene> _scene	  = nullptr; // 현재 장면
	std::unique_ptr<Scene> _nextScene = nullptr;
	std::function<bool()>  _restart   = nullptr; // 처음 장면을 다시
	unsigned int           _width     = 0;
	unsigned int           _height    = 0;

private:
	bool ChangeScene();

public:
	bool Initialize(unsigned int width, unsigned int height);
	bool Update(float deltaTime);
	bool RestartScene();

	Scene* GetScene() const;

public:
	template<typename T>
	bool CreateSceneMode(Engine* engine)
	{
		_restart = [this, engine]() { return CreateNextScene<T>(engine); };
		return _scene->CreateSceneMode<T>(engine);
	}

	template<typename T>
	bool CreateNextScene(Engine* engine)
	{
		auto scene = std::make_unique<Scene>();
		if (!scene->Initialize(_width, _height) || !scene->CreateSceneMode<T>(engine))
			return false;
		_nextScene = std::move(scene);
		return true;
	}
};

