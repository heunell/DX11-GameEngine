#include "TestSceneMode.h"
#include "Core/Engine.h"
#include "Component/SpriteComponent.h"
#include "Component/ColliderBox2D.h"
#include "Component/ColliderCircle.h"
#include "Object/CameraObject.h"

bool TestSceneMode::Initialize()
{
    ResourceManager*  resourceManager  = _engine->GetResourceManager();
    CollisionManager* collisionManager = _engine->GetCollisionManager();
    ID3D11Device*     device           = _engine->GetDevice()->GetDevice();

    // 사각형 2개
    _leftObj = _scene->CreateGameObject<GameObject>("LeftBox");
    auto* leftSprite = _leftObj->CreateComponent<SpriteComponent>();
    leftSprite->SetMesh(resourceManager->GetMesh("Quad"));
    leftSprite->SetShader(resourceManager->GetShader("ColorShader"));
    leftSprite->SetSize(200.0f, 200.0f);
    _leftObj->GetTransform()->SetPosition(-250.0f, 0.0f, 0.0f);
    // Collider
    auto* leftCollider = _leftObj->CreateComponent<ColliderBox2D>();
    leftCollider->SetParent(leftSprite);
    leftCollider->SetSize(200.0f, 200.0f);
    leftCollider->SetProfile(collisionManager->FindProfile("Player"));

    _rightObj = _scene->CreateGameObject<GameObject>("RightBox");
    auto* rightSprite = _rightObj->CreateComponent<SpriteComponent>();
    rightSprite->SetMesh(resourceManager->GetMesh("Quad"));
    rightSprite->SetShader(resourceManager->GetShader("ColorShader"));
    rightSprite->SetSize(150.0f, 150.0f);
    _rightObj->GetTransform()->SetPosition(250.0f, 0.0f, 0.0f);
    // Collider
    auto* rightCollider = _rightObj->CreateComponent<ColliderBox2D>();
    rightCollider->SetParent(rightSprite);
    rightCollider->SetSize(150.0f, 150.0f);

    // 고양이
    if (!resourceManager->LoadTexture(device, "Test", L"image.png"))
        return false;
    auto sequence = resourceManager->GetAnimSequence2D("TestAnim");
    if(!sequence)
    {
        if (!resourceManager->CreateAnimSequence2D("TestAnim", "Test"))
            return false;
        sequence = resourceManager->GetAnimSequence2D("TestAnim");
        sequence->AddFrame(Vector2( 0.0f,  0.0f), Vector2(50.0f, 50.0f));
        sequence->AddFrame(Vector2(50.0f,  0.0f), Vector2(50.0f, 50.0f));
        sequence->AddFrame(Vector2( 0.0f, 50.0f), Vector2(50.0f, 50.0f));
        sequence->AddFrame(Vector2(50.0f, 50.0f), Vector2(50.0f, 50.0f));
    }
    auto  spriteObj = _scene->CreateGameObject<GameObject>("Cat");
    auto* sprite = spriteObj->CreateComponent<SpriteComponent>();
    sprite->SetMesh(resourceManager->GetMesh("SpriteQuad"));
    sprite->SetShader(resourceManager->GetShader("SpriteShader"));
    sprite->CreateAnimation()->AddAnimation(sequence, "Cat", true, 2.0f);

    // Circle Collider
    auto* catCollider = spriteObj->CreateComponent<ColliderCircle>();
    catCollider->SetParent(sprite);
    catCollider->SetRadius(25.0f);
    catCollider->SetProfile(collisionManager->FindProfile("PlayerAttack"));

    // 숫자
    if (!resourceManager->LoadTexture(device, "AnimTest", L"AnimTest.png"))
        return false;
    auto numberSequence = resourceManager->GetAnimSequence2D("Number");
    if(!numberSequence)
    {
        if (!resourceManager->CreateAnimSequence2D("Number", "AnimTest"))
            return false;
        numberSequence = resourceManager->GetAnimSequence2D("Number");
        for (int i = 0; i < 4; ++i)
            numberSequence->AddFrame(Vector2(i * 32.0f, 0.0f), Vector2(32.0f, 32.0f));
    }
    auto  numberObj = _scene->CreateGameObject<GameObject>("Number");
    auto* numberSprite = numberObj->CreateComponent<SpriteComponent>();
    numberSprite->SetMesh(resourceManager->GetMesh("SpriteQuad"));
    numberSprite->SetShader(resourceManager->GetShader("SpriteShader"));
    numberSprite->CreateAnimation()->AddAnimation(numberSequence, "Count", true, 2.0f);
    numberObj->GetTransform()->SetScale(4.0f, 4.0f);
    numberObj->GetTransform()->SetPosition(0.0f, 200.0f, 0.0f);

    // Circle Collider
    auto* numberCollider = numberObj->CreateComponent<ColliderCircle>();
    numberCollider->SetParent(numberSprite);
    numberCollider->SetRadius(16.0f);

    // 카메라
    auto* cameraObject = _scene->CreateGameObject<CameraObject>("MainCamera");
    _camera = cameraObject->GetCamera();
    _camera->Initialize(_engine->GetWidth(), _engine->GetHeight());
    _scene->GetCameraManager()->SetCurrentCamera(_camera);
    return true;
}

void TestSceneMode::Update(float deltaTime)
{
    InputManager* input = _engine->GetInputManager();

    // 카메라 이동, 줌
    auto cameraPos = _camera->GetTransform()->GetPosition();
    Vector2 cameraMove;
    if (input->GetKey(VK_LEFT))
        cameraMove.x -= 1.0f;
    if (input->GetKey(VK_RIGHT))
        cameraMove.x += 1.0f;
    if (input->GetKey(VK_DOWN))
        cameraMove.y -= 1.0f;
    if (input->GetKey(VK_UP))
        cameraMove.y += 1.0f;
    _camera->GetTransform()->SetPosition(cameraPos.x + cameraMove.x * 300.0f * deltaTime, cameraPos.y + cameraMove.y * 300.0f * deltaTime, cameraPos.z);

    if (input->GetKeyDown('Q'))
        _camera->SetZoom(_camera->GetZoom() + 1.0f);
    if (input->GetKeyDown('E'))
        _camera->SetZoom(_camera->GetZoom() - 1.0f);

    // 사각형 자동 회전
    auto rot0 = _leftObj->GetTransform()->GetRotation();
    _leftObj->GetTransform()->SetRotation(rot0.x, rot0.y, rot0.z + 90.0f * deltaTime);
    auto rot1 = _rightObj->GetTransform()->GetRotation();
    _rightObj->GetTransform()->SetRotation(rot1.x, rot1.y, rot1.z - 150.0f * deltaTime);

    // 'A' 'D' leftObj 사각형 이동
    float direction = 0.0f;
    if (input->GetKey('A'))
        direction -= 1.0f;
    if (input->GetKey('D'))
        direction += 1.0f;
    auto transform = _leftObj->GetTransform();
    auto position  = transform->GetPosition();
    transform->SetPosition(position.x + direction * 300.0f * deltaTime, position.y, position.z);

    // 마우스 좌클릭으로 rightObj 사각형 이동
    if (input->GetKey(VK_LBUTTON))
    {
        auto mouse = _camera->ScreenToWorld(input->GetMousePos());
        _rightObj->GetTransform()->SetPosition(mouse.x, mouse.y);
    }
}
