#include "Gizmo.h"
#include "imgui/imgui.h"

Vector2 Gizmo::GetAxisX(const Transform* transform) const
{
    if(_type != eGizmoType::Scale)
        return Vector2(1.0f, 0.0f);

    float angle = DegToRad(transform->GetRotation().z);
    return Vector2(cosf(angle), sinf(angle));
}

eGizmoAxis Gizmo::FindAxis(const Vector2& point, const Vector2& axisX) const
{
    if(_type == eGizmoType::Rotate)
        return fabsf(point.Length() - _length) < 8.0f ? eGizmoAxis::All : eGizmoAxis::None;
    
    float x = point.Dot(axisX);
    float y = point.Dot(Vector2(-axisX.y, axisX.x));
    if(fabsf(x) < 10.0f && fabsf(y) < 10.0f)
        return eGizmoAxis::All;
    if(x > 0.0f && x < _length + 12.0f && fabsf(y) < 8.0f)
        return eGizmoAxis::X;
    if(y > 0.0f && y < _length + 12.0f && fabsf(x) < 8.0f)
        return eGizmoAxis::Y;
    return eGizmoAxis::None;
}

void Gizmo::Drag(Transform* transform, const Vector2& mouse, float zoom)
{
    Vector3 position = _start.GetPosition();
    Vector3 rotation = _start.GetRotation();
    Vector3 scale    = _start.GetScale();
    Vector2 move     = mouse - _startMouse;

    if(_type == eGizmoType::Move)
    {
        if(_axis != eGizmoAxis::Y)
            position.x += move.x;
        if(_axis != eGizmoAxis::X)
            position.y += move.y;
        transform->SetPosition(position.x, position.y, position.z);
    }
    else if(_type == eGizmoType::Rotate)
    {
        Vector2 center(position.x, position.y);
        Vector2 from = _startMouse - center;
        Vector2 to   = mouse - center;
        float angle  = atan2f(from.x * to.y - from.y * to.x, from.Dot(to));
        transform->SetRotation(rotation.x, rotation.y, rotation.z + RadToDeg(angle));
    }
    else
    {
        Vector2 axisX = GetAxisX(&_start);
        float x = move.Dot(axisX) * zoom / _length;
        float y = move.Dot(Vector2(-axisX.y, axisX.x)) * zoom / _length;
        if(_axis == eGizmoAxis::X)
            y = 0.0f;
        else if(_axis == eGizmoAxis::Y)
            x =0.0f;
        else
            x = y = x + y;
        transform->SetScale(scale.x * (1.0f + x), scale.y * (1.0f + y), scale.z);
    }
}

void Gizmo::SetType(eGizmoType type)
{
    _type = type;
    _axis = eGizmoAxis::None;
}

bool Gizmo::Update(Transform* transform, const CameraComponent* camera, const Vector2& mouse, bool hovered)
{
    Vector2 mouseWorld = camera->ScreenToWorld(mouse);
    if(hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        Vector3 position = transform->GetPosition();
        Vector2 origin   = camera->WorldToScreen(Vector2(position.x, position.y));
        _axis            = FindAxis(mouse - origin, GetAxisX(transform));
        _startMouse      = mouseWorld;
        _start           = *transform;
    }
    if(!ImGui::IsMouseDown(ImGuiMouseButton_Left))
        _axis = eGizmoAxis::None;
    if(_axis == eGizmoAxis::None)
        return false;
    Drag(transform, mouseWorld, camera->GetZoom());
    return true;
}

void Gizmo::Draw(const Transform* transform, const CameraComponent* camera, const Vector2& center) const
{
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    ImU32 red   = IM_COL32(230, 60 , 60 , 255);
    ImU32 green = IM_COL32(80 , 200, 80 , 255);
    ImU32 blue  = IM_COL32(80 , 150, 255, 255);

    Vector3 position = transform->GetPosition();
    Vector2 screen   = camera->WorldToScreen(Vector2(position.x, position.y));
    ImVec2  origin(center.x + screen.x, center.y - screen.y);

    if(_type == eGizmoType::Rotate)
    {
        drawList->AddCircle(origin, _length, blue, 0, 3.0f);
        return;
    }

    Vector2 axisX = GetAxisX(transform);
    ImVec2 endX(origin.x + axisX.x * _length, origin.y - axisX.y * _length);
    ImVec2 endY(origin.x - axisX.y * _length, origin.y - axisX.x * _length);
    drawList->AddLine(origin, endX, red,   3.0f);
    drawList->AddLine(origin, endY, green, 3.0f);
    if(_type == eGizmoType::Move)
    {
        drawList->AddTriangleFilled(ImVec2(endX.x + 12.0f, endX.y), ImVec2(endX.x, endX.y + 6.0f), ImVec2(endX.x, endX.y - 6.0f), red);
        drawList->AddTriangleFilled(ImVec2(endY.x, endY.y - 12.0f), ImVec2(endY.x + 6.0f, endY.y), ImVec2(endY.x - 6.0f, endY.y), green);
    }
    else
    {
        drawList->AddRectFilled(ImVec2(endX.x - 6.0f, endX.y - 6.0f), ImVec2(endX.x + 6.0f, endX.y + 6.0f), red);
        drawList->AddRectFilled(ImVec2(endY.x - 6.0f, endY.y - 6.0f), ImVec2(endY.x + 6.0f, endY.y + 6.0f), green);
    }
    drawList->AddRectFilled(ImVec2(origin.x - 7.0f, origin.y - 7.0f), ImVec2(origin.x + 7.0f, origin.y + 7.0f), blue);
}
