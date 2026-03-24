#pragma once
#include "GameMode.h"

class Cube : public GameMode
{
public:
	Cube() = default;
	void Update(float deltaTime, Input* pInput) override;
	
	void ExecuteBehaviour(float deltaTime = 0.f) override;

private:
	const float m_JumpPower{ 450.f };
	bool m_IsJumping{};
	const float m_RotationSpeed{ -215.f };

	const float m_TerminalVelocity{ -800.0f };

	void Jump();
	void HandleGravity(float deltaTime) override;
	void HandleRotation(float deltaTime) override;
};

