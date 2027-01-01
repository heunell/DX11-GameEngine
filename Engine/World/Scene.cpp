#include "Scene.h"
#include "../Component/ColliderComponent.h"
#include "../Core/Log.h"

void Scene::CheckCollision()
{
    std::vector<ColliderComponent*> colliders;
    for (const auto& object : _objects)
    {
        if (!object->IsActive())
            continue;   // Destroy 된 오브젝트 판정 제외
        for (const auto& component : object->GetComponents())
        {
            auto* collider = dynamic_cast<ColliderComponent*>(component.get());
            if (!collider || !collider->IsActive())
                continue;
            collider->ResetCollision();
            colliders.push_back(collider);
        }
    }
    for (size_t i = 0; i < colliders.size(); ++i)
    {
        for (size_t j = i + 1; j < colliders.size(); ++j)
        {
            if (!colliders[i]->CanCollide(colliders[j])) // 한쪽이라도 무시하면 → 판정 자체를 건너뜀
                continue;
            if (!colliders[i]->Collide(colliders[j]))
                continue;
            colliders[i]->AddCollision(colliders[j]);
            colliders[j]->AddCollision(colliders[i]);
        }
    }
    for (auto* collider : colliders)
        collider->CallCollisionCallback();
}

void Scene::RemoveDestroyed()
{
    for(const auto& object : _objects)
        for(const auto& component : object->GetComponents())
            if(!object->IsActive() || !component->IsActive())
                _cameraManager->RemoveCamera(component.get());

    std::erase_if(_objects, [](const std::unique_ptr<GameObject>& object)
                            {
                                return !object->IsActive();
                            });
    for(auto& object : _objects)
        object->RemoveComponents();
}

bool Scene::Initialize(unsigned int width, unsigned int height)
{
    _cameraManager = std::make_unique<CameraManager>();
    return _cameraManager->Initialize(width, height);
}

std::string Scene::Save(Engine* engine) const
{
    std::ostringstream file;
    for(const auto& object : _objects)
    {
        file << "Object " << std::quoted(object->GetName()) << '\n';
        for(const auto& component : object->GetComponents())
        {
            file << "Component " << component->GetTypeName() << '\n';
            if(component.get() == _cameraManager->GetCurrentCamera())
                file << "CurrentCamera\n";
            component->Save(file, engine);
        }
    }
    return file.str();
}

void Scene::Load(const std::string &text, Engine *engine)
{
    std::istringstream file(text);
    std::string line;
    GameObject* object    = nullptr;
    Component*  component = nullptr;
    while(std::getline(file, line))
    {
        std::istringstream stream(line);
        std::string key;
        stream >> key;
        if(key == "Object")
        {
            std::string name;
            stream >> std::quoted(name);
            object    = CreateGameObject<GameObject>(name);
            component = nullptr;
        }
        else if(key == "Component" && object)
        {
            std::string typeName;
            stream >> typeName;
            component = object->CreateComponent(typeName);
            if(!component)
                Log::Error("Unknown Component : " + typeName);
        }
        else if(key == "CurrentCamera")
            _cameraManager->SetCurrentCamera(dynamic_cast<CameraComponent*>(component));
        else if(component)
            component->Load(key, stream, engine);
    }
}

void Scene::Update(float deltaTime)
{
    if (_sceneMode)
        _sceneMode->Update(deltaTime);
    for (auto& object : _objects)
        object->Update(deltaTime);
    CheckCollision();
    RemoveDestroyed();
}

CameraManager* Scene::GetCameraManager() const
{
    return _cameraManager.get();
}

GameObject *Scene::FindObject(const std::string &name) const
{
    for(const auto& object : _objects)
        if(object->GetName() == name)
            return object.get();

    return nullptr;
}

const std::vector<std::unique_ptr<GameObject>>& Scene::GetObjects() const
{
    return _objects;
}
