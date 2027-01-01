#include "CameraComponent.h"
#include "../Core/Engine.h"

void CameraComponent::CreateProjectionMatrix()
{
    switch (_cameraType)
    {
    case eCameraType::Camera2D:
        _projMatrix = XMMatrixOrthographicLH(_width / _zoom, _height / _zoom, 0.0f, 1000.0f);
        break;
    case eCameraType::Camera3D:
        _projMatrix = XMMatrixPerspectiveFovLH(DegToRad(_viewAngle), _width / _height, 0.1f, _distance);
        break;
    case eCameraType::UI:
        _projMatrix = XMMatrixOrthographicLH(_width, _height, 0.0f, 1000.0f);
        break;
    default:
        assert(false);
        break;
    }
}

void CameraComponent::Initialize(unsigned int width, unsigned int height, eCameraType cameraType)
{
    _width      = (float)width;
    _height     = (float)height;
    _cameraType = cameraType;
    CreateProjectionMatrix();
}

void CameraComponent::SetSize(unsigned int width, unsigned int height)
{
    _width  = (float)width;
    _height = (float)height;
    CreateProjectionMatrix();
}

void CameraComponent::SetZoom(float zoom)
{
    if (zoom <= 0.0f)
        return;
    _zoom = zoom;
    CreateProjectionMatrix();
}

void CameraComponent::SetViewAngle(float viewAngle)
{
    _viewAngle = viewAngle;
    CreateProjectionMatrix();
}

void CameraComponent::SetDistance(float distance)
{
    _distance = distance;
    CreateProjectionMatrix();
}

float CameraComponent::GetZoom() const
{
    return _zoom;
}

eCameraType CameraComponent::GetCameraType() const
{
    return _cameraType;
}

const Matrix& CameraComponent::GetProjMatrix() const
{
    return _projMatrix;
}

Matrix CameraComponent::GetViewMatrix() const
{
    if (_cameraType == eCameraType::UI)
        return Matrix();
    return Matrix::StaticInverse(GetWorldMatrix());
}

Vector2 CameraComponent::ScreenToWorld(const Vector2& screenPos) const
{
    Vector3 world = Vector3(screenPos.x / _zoom, screenPos.y / _zoom, 0.0f).TransformCoord(GetWorldMatrix());
    return Vector2(world.x, world.y);
}

Vector2 CameraComponent::WorldToScreen(const Vector2 &worldPos) const
{
    Vector3 view = Vector3(worldPos.x, worldPos.y, 0.0f).TransformCoord(GetViewMatrix());
    return Vector2(view.x * _zoom, view.y * _zoom);
}

const char* CameraComponent::GetTypeName() const
{
    return "Camera";
}

void CameraComponent::Save(std::ostream& file, Engine* engine) const
{
    SceneComponent::Save(file, engine);
    file << "CameraType " << (int)_cameraType << '\n';
    file << "Zoom "       << _zoom            << '\n';
    file << "ViewAngle "  << _viewAngle       << '\n';
    file << "Distance "   << _distance        << '\n';
}

void CameraComponent::Load(const std::string& key, std::istream& line, Engine* engine)
{
    if(key == "CameraType")
    {
        int type = 0;
        line >> type;
        Initialize(engine->GetWidth(), engine->GetHeight(), (eCameraType)type);
        return;
    }
    float value = 0.0f;
    if(key == "Zoom")
    {
        line >> value;
        SetZoom(value);
    }
    else if(key == "ViewAngle")
    {
        line >> value;
        SetViewAngle(value);
    }
    else if(key == "Distance")
    {
        line >> value;
        SetDistance(value);
    }
    else
        SceneComponent::Load(key, line, engine);
}