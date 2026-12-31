#pragma once
#include "SceneComponent.h"

class CameraComponent : public SceneComponent
{
private:
	eCameraType _cameraType = eCameraType::Camera2D;
	float       _width      = 0.0f;
	float       _height     = 0.0f;
	float       _zoom       = 1.0f;
	float       _viewAngle  = 90.0f;
	float       _distance   = 1000.0f;
	Matrix		_projMatrix;

private:
	void CreateProjectionMatrix();

public:
	void Initialize(unsigned int width, unsigned int height, eCameraType cameraType = eCameraType::Camera2D);
	void SetSize(unsigned int width, unsigned int height);
	void SetZoom(float zoom);
	void SetViewAngle(float viewAngle);
	void SetDistance(float distance);

	float		  GetZoom()		  const;
	eCameraType   GetCameraType() const;
	const Matrix& GetProjMatrix() const;
	Matrix		  GetViewMatrix() const;
	Vector2		  ScreenToWorld(const Vector2& screenPos) const;
	Vector2       WorldToScreen(const Vector2& worldPos)  const;

public:
	virtual const char* GetTypeName() const override;
	virtual void Save(std::ostream& file, Engine* engine) const override;
	virtual void Load(const std::string& key, std::istream& line, Engine* engine) override;
};

