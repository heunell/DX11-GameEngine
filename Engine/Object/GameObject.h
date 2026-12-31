#pragma once
#include "../Core/GameInfo.h"
#include "../Component/SceneComponent.h"

class GameObject
{
public:
    GameObject()  = default;
    virtual ~GameObject() = default;
    GameObject(const GameObject&)              = delete;
    GameObject(GameObject&&)                   = delete;
    GameObject& operator = (const GameObject&) = delete;
    GameObject& operator = (GameObject&&)      = delete;

private:
    std::vector<std::unique_ptr<Component>> _components; // 모든 컴포넌트의 소유자
    SceneComponent*                         _root = nullptr;
    void Register(std::unique_ptr<Component> component);

private:
    bool        _isActive = true;
    float       _lifeSpan = 0.0f;
    std::string _name;

public:
    virtual bool Initialize();
    void Update(float deltaTime); 
    void Destroy();
    void RemoveComponents();
    void SetLifeSpan(float lifeSpan);
    void SetName(const std::string& name);
    bool IsActive() const;
    Transform* GetTransform() const;
    SceneComponent* GetRoot() const;
    const std::vector<std::unique_ptr<Component>>& GetComponents() const;
    const std::string& GetName() const;
    Component* CreateComponent(const std::string& typeName); // 파일의 이름으로 생성

public:
    template <typename T>
    T* CreateComponent()
    {
        static_assert(std::is_base_of<Component, T>::value, "T는 Component를 상속해야합니다.");
        auto component = std::make_unique<T>();
        T*   raw       = component.get();
        Register(std::move(component));
        return raw;
    }
};