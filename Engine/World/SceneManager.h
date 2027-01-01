#pragma once
#include "Scene.h"
#include <filesystem>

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
	std::unique_ptr<Scene>                  _scene	     = nullptr; // 현재 장면
	std::unique_ptr<Scene>                  _nextScene   = nullptr;
	std::function<bool(const std::string&)> _createScene = nullptr; // 저장된 내용으로 장면 생성
	std::filesystem::path                   _scenePath;				// 열려있는 파일 (새 장면이면 비어 있음)
	std::string           					_savedText;				// 마지막으로 저장한 내용
	std::string                             _keepText;				// Play 직전 내용
	Engine* 	 _engine = nullptr;
	bool         _isKeep = false;
	unsigned int _width  = 0;
	unsigned int _height = 0;

private:
	bool ChangeScene();
	std::string GetText() const; // 저장할 내용

public:
	bool Initialize(unsigned int width, unsigned int height);
	bool Update(float deltaTime);
	bool OpenScene(const std::filesystem::path& scenePath); // 비어있으면 새 장면
	bool SaveScene(const std::filesystem::path& scenePath);
	void KeepScene();
	bool ReturnScene();
	bool IsSaved() const;

	Scene* GetScene() const;
	const std::filesystem::path& GetScenePath() const;

public:
	template<typename T>
	bool CreateSceneMode(Engine* engine, const std::filesystem::path& scenePath)
	{
		_engine = engine;
		_createScene = [this, engine](const std::string& text) { return CreateNextScene<T>(engine, text); };
		return OpenScene(scenePath) && ChangeScene();
	}

	template<typename T>
	bool CreateNextScene(Engine* engine, const std::string& text)
	{
		auto scene = std::make_unique<Scene>();
		if (!scene->Initialize(_width, _height) || !scene->CreateSceneMode<T>(engine, text))
			return false;
		_nextScene = std::move(scene);
		return true;
	}
};

