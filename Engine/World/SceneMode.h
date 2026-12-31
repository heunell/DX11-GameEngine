#pragma once

class Scene;
class Engine;

class SceneMode
{
	friend class Scene;

public:
	SceneMode()			 = default;
	virtual ~SceneMode() = default;
	SceneMode(const SceneMode&)				 = delete;
	SceneMode(SceneMode&&)					 = delete;
	SceneMode& operator = (const SceneMode&) = delete;
	SceneMode& operator = (SceneMode&&)		 = delete;

protected:
	Scene*  _scene  = nullptr; // 이 모드가 속한 Scene
	Engine* _engine = nullptr; // Resource, Input, Device 접근용

public:
	virtual bool LoadResource();
	virtual bool Initialize();
	virtual void Update(float deltaTime);
};