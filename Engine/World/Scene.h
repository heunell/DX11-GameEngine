#pragma once
#include "../Object/GameObject.h"
#include "CameraManager.h"
#include "SceneMode.h"

class Scene
{
public:
	Scene()  = default;
	~Scene() = default;
	Scene(const Scene&)              = delete;
	Scene(Scene&&)		             = delete;
	Scene& operator = (const Scene&) = delete;
	Scene& operator = (Scene&&)		 = delete;

private:
	std::unique_ptr<CameraManager>			 _cameraManager = nullptr;
	std::unique_ptr<SceneMode>               _sceneMode     = nullptr;
	std::vector<std::unique_ptr<GameObject>> _objects;

private:
	void CheckCollision();
	void RemoveDestroyed();

public:
	bool Initialize(unsigned int width, unsigned int height);
	void Update(float deltaTime);

	std::string Save(Engine* engine) const;
	void Load(const std::string& text, Engine* engine);

	CameraManager* GetCameraManager() const;
	GameObject*    FindObject(const std::string& name) const;
	const std::vector<std::unique_ptr<GameObject>>& GetObjects() const;

public:
	template<typename T>
	bool CreateSceneMode(Engine* engine, const std::string& text)
	{
		static_assert(std::is_base_of<SceneMode, T>::value, "T는 SceneMode를 상속해야합니다.");
		_sceneMode = std::make_unique<T>();
		_sceneMode->_scene  = this;
		_sceneMode->_engine = engine;
		if(!_sceneMode->LoadResource())
			return false;
		Load(text, engine);
		return _sceneMode->Initialize();
	}

	template<typename T>
	T* CreateGameObject(const std::string& name)
	{
		static_assert(std::is_base_of<GameObject, T>::value, "T는 GameObject를 상속해야합니다.");
		auto object = std::make_unique<T>();
		T*   raw    = object.get();
		object->SetName(name);
		if (!object->Initialize())
			return nullptr;
		_objects.push_back(std::move(object));
		return raw;
	}
};

