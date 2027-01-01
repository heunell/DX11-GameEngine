#pragma once
#include "SceneComponent.h"

class ColliderComponent : public SceneComponent
{
private:
	std::vector<ColliderComponent*>         _prevColliders;    // 지난 프레임에 겹쳤던 상대
	std::vector<ColliderComponent*>         _currentColliders; // 이번 프레임에 겹친 상대
	std::function<void(ColliderComponent*)> _enterCallback = nullptr;
	std::function<void(ColliderComponent*)> _exitCallback  = nullptr;
	CollisionProfile*						_profile	   = nullptr; // 없다면 모두 충돌

public:
	void ResetCollision();						 // 판정 전 : 이번 → 지난
	void AddCollision(ColliderComponent* other); // 이번 프레임에 겹친 상대 기록
	void CallCollisionCallback();				 // 지난 / 이번 비교 → Enter, Exit
	void SetEnterCallback(std::function<void(ColliderComponent*)> callback);
	void SetExitCallback(std::function<void(ColliderComponent*)> callback);
	void SetProfile(CollisionProfile* profile);
	bool IsColliding() const;
	bool CanCollide(const ColliderComponent* other) const; // Profile 기준으로 판정할 상대인지

public:
	virtual bool Collide(ColliderComponent* other) = 0; // 모양별로 판정
	virtual Matrix GetRenderMatrix() const		   = 0; // 크기 * 월드 (디버그 출력, 판정 정보 공용)

public:
	// Inspector
	const CollisionProfile* GetProfile() const;

public:
	void Save(std::ostream& file, Engine* engine) const override;
	void Load(const std::string& key, std::istream& line, Engine* engine) override;
};

