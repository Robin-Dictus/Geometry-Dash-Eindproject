#pragma once
#include "GameMode.h"
#include "Tween.h"

class Ship final : public GameMode
{
public:
	Ship();

	void ExecuteBehaviour(float deltaTime = 0.f) override;

private:
	Tween m_RotationTweening{};
	const float m_RiseStrength{ 2200.f };
	float m_TargetAngle{ 0.f };
	const float m_TweenDuration{ 0.2f };

	void HandleRotation(float deltaTime) override;
};