#pragma once
#include "GameMode.h"

class Ufo final : public GameMode
{
public:
	Ufo();

	void Update(float deltaTime, Input* pInput) override;
	void ExecuteBehaviour(float deltaTime = 0.f) override;

private:
	const float m_JumpHeight{ 1.5f };
	const float m_MiniJumpHeight{ 1.2f };
	
	float m_JumpPower{};

	void HandleRotation(float deltaTime) override;
	void HandleInput(Input* pInput, float deltaTime = 0.f) override;
};