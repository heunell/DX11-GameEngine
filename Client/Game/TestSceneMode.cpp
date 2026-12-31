#include "TestSceneMode.h"
#include "Core/Engine.h"

bool TestSceneMode::LoadResource()
{
    ResourceManager* resourceManager = _engine->GetResourceManager();
    ID3D11Device*    device          = _engine->GetDevice()->GetDevice();

    // 고양이
    if(!resourceManager->LoadTexture(device, "Test", L"image.png"))
        return false;
    
    auto sequence = resourceManager->GetAnimSequence2D("TestAnim");
    if(!sequence)
    {
        if(!resourceManager->CreateAnimSequence2D("TestAnim", "Test"))
            return false;
        
        sequence = resourceManager->GetAnimSequence2D("TestAnim");
        sequence->AddFrame(Vector2( 0.0f,  0.0f), Vector2(50.0f, 50.0f));
        sequence->AddFrame(Vector2(50.0f,  0.0f), Vector2(50.0f, 50.0f));
        sequence->AddFrame(Vector2( 0.0f, 50.0f), Vector2(50.0f, 50.0f));
        sequence->AddFrame(Vector2(50.0f, 50.0f), Vector2(50.0f, 50.0f));
    }

    // 숫자
    if(!resourceManager->LoadTexture(device, "AnimTest", L"AnimTest.png"))
        return false;
    
    auto numberSequence = resourceManager->GetAnimSequence2D("Number");
    if(!numberSequence)
    {
        if(!resourceManager->CreateAnimSequence2D("Number", "AnimTest"))
            return false;
        numberSequence = resourceManager->GetAnimSequence2D("Number");
        for(int i = 0; i<4; ++i)
            numberSequence->AddFrame(Vector2(i * 32.0f, 0.0f), Vector2(32.0f, 32.0f));
    }
    return true;
}

void TestSceneMode::Update(float deltaTime)
{
    InputManager*    input    = _engine->GetInputManager();
    CameraComponent* camera   = _scene->GetCameraManager()->GetCurrentCamera();
    GameObject*      leftObj  = _scene->FindObject("LeftBox");
    GameObject*      rightObj = _scene->FindObject("RightBox"); 

    // 카메라 이동, 줌
    auto cameraPos = camera->GetTransform()->GetPosition();
    Vector2 cameraMove;
    if (input->GetKey(VK_LEFT))
        cameraMove.x -= 1.0f;
    if (input->GetKey(VK_RIGHT))
        cameraMove.x += 1.0f;
    if (input->GetKey(VK_DOWN))
        cameraMove.y -= 1.0f;
    if (input->GetKey(VK_UP))
        cameraMove.y += 1.0f;
    camera->GetTransform()->SetPosition(cameraPos.x + cameraMove.x * 300.0f * deltaTime, cameraPos.y + cameraMove.y * 300.0f * deltaTime, cameraPos.z);

    if (input->GetKeyDown('Q'))
        camera->SetZoom(camera->GetZoom() + 1.0f);
    if (input->GetKeyDown('E'))
        camera->SetZoom(camera->GetZoom() - 1.0f);

    if (leftObj)
    {
        // 자동 회전 + 'A' / 'D' 좌우이동
        auto transform = leftObj->GetTransform();
        auto rotation  = transform->GetRotation();
        auto position  = transform->GetPosition();
        float direction = 0.0f;
        if (input->GetKey('A'))
            direction -= 1.0f;
        if (input->GetKey('D'))
            direction += 1.0f;
        transform->SetRotation(rotation.x, rotation.y, rotation.z + 90.0f * deltaTime);
        transform->SetPosition(position.x + direction * 300.0f * deltaTime, position.y, position.z);
    }

    if (rightObj)
    {
        // 자동회전 + 마우스 좌클릭 → 좌표로 이동
        auto transform = rightObj->GetTransform();
        auto rotation  = transform->GetRotation();
        transform->SetRotation(rotation.x, rotation.y, rotation.z - 150.0f * deltaTime);
        if (input->GetKey(VK_LBUTTON))
        {
            auto mouse = camera->ScreenToWorld(input->GetMousePos());
            transform->SetPosition(mouse.x, mouse.y);
        }
    }
}
