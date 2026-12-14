#include "framework.h"
#include "Core/Engine.h"
#include "Game/TestSceneMode.h"

bool Engine::_isRun = false;

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR    lpCmdLine,
    _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    Engine engine;
    if (!engine.Initialize(hInstance, L"DirectX11 Client Engine", 1280, 720))
        return 0;
    std::filesystem::path profilePath = engine.GetPathManager()->FindPath(TABLE_PATH) / L"CollisionProfile.csv";
    if(!engine.GetCollisionManager()->LoadProfile(profilePath))
        return 0;
    if (!engine.GetSceneManager()->CreateSceneMode<TestSceneMode>(&engine))
        return 0;
    return engine.Run();
}
