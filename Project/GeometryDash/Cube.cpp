#include "pch.h"
#include "Cube.h"
#include "GameMode.h"
#include "Texture.h"

#include <iostream>

void Cube::Update(float deltaTime, Input* pInput)
{
	GameMode::Update(deltaTime, pInput);

	if (IsOnGround())
	{
		SetAngle(0.f);
	}
}

void Cube::ExecuteBehaviour(float deltaTime)
{
	Jump();
}

void Cube::HandleGravity(float deltaTime)
{
	GameMode::HandleGravity(deltaTime);
	
	if (!IsOnGround())
	{
		if (std::abs(GetVelocity().y) > std::abs(m_TerminalVelocity))
		{
			if (IsGravityFlipped())
			{
				SetVelocity(GetVelocity().x, -m_TerminalVelocity);
			}

			else
			{
				SetVelocity(GetVelocity().x, m_TerminalVelocity);
			}
		}

		HandleRotation(deltaTime);
	}
}

void Cube::HandleRotation(float deltaTime)
{
	SetAngle(GetAngle() + m_RotationSpeed * deltaTime);
}

void Cube::Jump()
{
	if (IsOnGround())
	{
		if (IsGravityFlipped())
		{
			SetVelocity(GetVelocity().x, -m_JumpPower);
		}

		else
		{
			SetVelocity(GetVelocity().x, m_JumpPower);
		}
	}
}
