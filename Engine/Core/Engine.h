#pragma once
#include <memory>
#include "GameInfo.h"
#include "Device.h"
#include "Timer.h"
#include "PathManager.h"
#include "../Asset/ResourceManager.h"
#include "../Render/RenderManager.h"
#include "../Render/RenderTarget.h"
#include "../Input/InputManager.h"
#include "../World/SceneManager.h"
#include "../Collision/CollisionManager.h"
#include "../Component/CameraComponent.h"
#include "../Editor/ImGuiManager.h"

class Engine
{
public:
	Engine()  = default;
	~Engine() = default;
	Engine(const Engine&)              = delete;
	Engine(Engine&&)	               = delete;
	Engine& operator = (const Engine&) = delete;
	Engine& operator = (Engine&&)	   = delete;

private:
	HINSTANCE	    _hInst          = nullptr;
	HWND		    _hWnd           = nullptr;
	wchar_t         _className[256] = {};
	wchar_t         _titleName[256] = {};
	unsigned int    _width          = 0;
	unsigned int    _height         = 0;
	float		    _clearColor[4]  = { 0.1f, 0.2f, 0.4f, 1.f };
	ePlayState      _playState      = ePlayState::Play;
	CameraComponent _editorCamera;

	std::unique_ptr<Device>           _device           = nullptr;
	std::unique_ptr<Timer>            _timer            = nullptr;
	std::unique_ptr<PathManager>	  _pathManager      = nullptr;
	std::unique_ptr<InputManager>     _inputManager     = nullptr;
	std::unique_ptr<ResourceManager>  _resourceManager  = nullptr;
	std::unique_ptr<RenderManager>    _renderManager    = nullptr;
	std::unique_ptr<RenderTarget>     _viewportTarget   = nullptr;
	std::unique_ptr<SceneManager>     _sceneManager     = nullptr;
	std::unique_ptr<CollisionManager> _collisionManager = nullptr;
	std::unique_ptr<ImGuiManager>	  _imGuiManager		= nullptr;

	static bool _isRun;	// WndProc(static)에서 루프 종료를 알리기 위한 플래그
	static bool _isClose;
	static unsigned int _resizeWidth;
	static unsigned int _resizeHeight;

public:
	bool Initialize(HINSTANCE hInst, const wchar_t* title, unsigned int width = 1280, unsigned int height = 720);
	int  Run();

public:
	HWND	          GetHWnd()             const { return _hWnd; }
	Device*           GetDevice()           const { return _device.get(); }
	PathManager*      GetPathManager()      const { return _pathManager.get(); }
	ResourceManager*  GetResourceManager()  const { return _resourceManager.get(); }
	InputManager*     GetInputManager()     const { return _inputManager.get(); }
	SceneManager*     GetSceneManager()     const { return _sceneManager.get(); }
	CollisionManager* GetCollisionManager() const { return _collisionManager.get(); }
	RenderTarget*	  GetViewportTarget()   const { return _viewportTarget.get(); }
	RenderManager*    GetRenderManager()    const { return _renderManager.get(); }
	unsigned int      GetWidth()            const { return _width; }
	unsigned int      GetHeight()           const { return _height; }
	ePlayState		  GetPlayState()		const { return _playState; }
	CameraComponent*  GetEditorCamera()           { return &_editorCamera; }

public:
	void SetPlayState(ePlayState state) { _playState = state; }

private:
	void RegisterWindowClass();
	bool CreateMainWindow();
	void Logic();
	void Render();

	static LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);
};

