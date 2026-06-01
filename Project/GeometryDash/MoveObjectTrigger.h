#pragma once
#include "Trigger.h"
#include "Vector2f.h"
#include "Tween.h"

class Player;

class MoveObjectTrigger final : public Trigger
{
public:
	explicit MoveObjectTrigger(float xPos, Player* pPlayer, Vector2f* positionRef, const Vector2f& targetPosition, float duration);
	explicit MoveObjectTrigger(const MoveObjectTrigger&) = default;
	explicit MoveObjectTrigger(MoveObjectTrigger&&) = default;

	MoveObjectTrigger& operator=(const MoveObjectTrigger&) = default;
	MoveObjectTrigger& operator=(MoveObjectTrigger&&) = default;

	~MoveObjectTrigger();
	
	void Update(float deltaTime) override;

	void Reset() override;
	
private:
	Vector2f* m_pPosition;
	Vector2f m_OriginalPosition;
	Vector2f m_TargetPosition{};

	Tween m_RefToTargetTweenX{};
	Tween m_RefToTargetTweenY{};

	float m_Duration{};

	void ExecuteEffect() override;
};