#pragma once
#include "Trigger.h"
#include "Tween.h"

class Player;

class RotateTrigger final : public Trigger
{
public:
	explicit RotateTrigger(float xPos, Player* pPlayer, Vector2f* rotationRef, float targetRotation, float duration);
	explicit RotateTrigger(const RotateTrigger&) = default;
	explicit RotateTrigger(RotateTrigger&&) = default;

	RotateTrigger& operator=(const RotateTrigger&) = default;
	RotateTrigger& operator=(RotateTrigger&&) = default;

	~RotateTrigger();

	void Update(float deltaTime) override;

	void Reset() override;

private:
	Vector2f* m_pRotation;
	float m_TargetRotation{};

	Tween m_RefToTargetTween{};
	
	float m_Duration{};

	void ExecuteEffect() override;
};

