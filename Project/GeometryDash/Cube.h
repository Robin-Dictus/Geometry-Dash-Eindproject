#pragma once
#include "GameMode.h"
#include "SpreadParticleSystem.h"
#include "Trail.h"

class Cube final : public GameMode
{
public:
	explicit Cube(Input* pInput);

	void Update(float deltaTime) override;
	void Draw() const override;
	
	void ExecuteBehaviour(float deltaTime = 0.f) override;

	void SetGravityFlipped(bool flipped) override;

private:
	float m_JumpPower{ 450.f };
	bool m_IsJumping{};
	const float m_RotationSpeed{ -207.7f };

	const float m_TerminalVelocity{ -1500.f };
	
	float m_JumpCooldown{ 0.f };
	const float m_JumpCooldownTime{ 0.1f };

	SpreadParticleSystem m_ParticleSystem;
	
	void Jump();
	void HandleGravity(float deltaTime) override;
	void HandleRotation(float deltaTime) override;

	void UpdateParticleSystem();

	void HandleParticleSystem(float deltaTime);
};

