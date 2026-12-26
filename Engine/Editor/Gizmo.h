#pragma once
#include "../Component/CameraComponent.h"

class Gizmo
{
private:
    eGizmoType _type  = eGizmoType::Move;
    eGizmoAxis _axis  = eGizmoAxis::None;
    float      _length = 80.0f;
    Vector2    _startMouse;
    Transform  _start;

private:
    Vector2    GetAxisX(const Transform* transform) const;
    eGizmoAxis FindAxis(const Vector2& point, const Vector2& axisX) const;

    void Drag(Transform* transform, const Vector2& mouse, float zoom);

public:
    void SetType(eGizmoType type);
    bool Update(Transform* transform, const CameraComponent* camera, const Vector2& mouse, bool hovered);
    void Draw(const Transform* transform, const CameraComponent* camera, const Vector2& center) const;
};

