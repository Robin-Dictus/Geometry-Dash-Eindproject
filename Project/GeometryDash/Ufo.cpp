#include "pch.h"
#include "Ufo.h"
#include "Level.h"

#include <iostream>

Ufo::Ufo(Input* pInput)
	: GameMode(pInput)
{
	m_JumpPower = std::sqrt(2.f * GameMode::GetGravityStrength() * (m_JumpHeight * Level::GetCellSize()));
}

void Ufo::ExecuteBehaviour(float deltaTime)
{
	float jumpHeight{};

	if (IsMini())
	{
		jumpHeight = m_MiniJumpHeight;
	}

	else
	{
		jumpHeight = m_JumpHeight;
	}

	m_JumpPower = std::sqrt(2.f * GameMode::GetGravityStrength() * (jumpHeight * Level::GetCellSize()));
	SetVelocity(Vector2f{ GetVelocity().x, m_JumpPower });
}

void Ufo::Update(float deltaTime)
{
	GameMode::Update(deltaTime);

	SetHavingEffect(true);
}

void Ufo::HandleInput(float deltaTime)
{
	if (PressedJumpKey())
	{
		ExecuteBehaviour();
	}
}

void Ufo::HandleRotation(float deltaTime)
{
}