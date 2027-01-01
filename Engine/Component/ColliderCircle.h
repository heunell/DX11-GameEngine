#pragma once
#include "ColliderComponent.h"

class ColliderCircle : public ColliderComponent
{
private:
	float _radius = 0.5f;

public:
	void SetRadius(float radius);
	CircleInfo GetInfo() const;
	bool Collide(ColliderComponent* other) override;
	Matrix GetRenderMatrix() const override;

public:
	// Inspector
	float GetRadius() const;

public:
	const char* GetTypeName() const override;
	void Save(std:: ostream& file, Engine* engine) const override;
	void Load(const std::string& key, std::istream& line, Engine* engine) override;

};

