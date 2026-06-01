#pragma once
#include "GameMode.h"
#include "Tween.h"
#include "Trail.h"
#include "SpreadParticleSystem.h"

class Input;

class Ship final : public GameMode
{
public:
	explicit Ship(Input* pInput);

	void Draw() const override;
	void Update(float deltaTime) override;

	void ExecuteBehaviour(float deltaTime = 0.f) override;
	void HandleGravity(float deltaTime) override;

	void Reset() override;
	void ClearTrail() override;
	void ResetTrail() override;

private:
	Trail m_Trail{ 35.f, Color4f{ 0.f, 1.f, 0.f, 1.f } };
	Tween m_RotationTweening{};
	const float m_RiseStrength{ 4000.f };
	const float m_TweenDuration{ 0.2f };
	float m_TargetAngle{ 0.f };

	SpreadParticleSystem m_ParticleSystem;

	const float m_TerminalGravity{ -640.f };
	const float m_TerminalFlying{ 800.f };

	void HandleRotation(float deltaTime) override;
	void UpdateParticleSystem();
};