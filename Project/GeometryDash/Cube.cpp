#include "pch.h"
#include "Cube.h"
#include "GameMode.h"
#include "Texture.h"
#include "Level.h"

#include <iostream>

Cube::Cube()
	: GameMode()
{
	const float jumpHeight{ 2.13f };

	m_JumpPower = std::sqrt(2.f * GameMode::GetGravityStrength() * Level::GetCellSize() * jumpHeight);

	UpdateParticleSystem();
}

void Cube::Update(float deltaTime, Input* pInput)
{
	GameMode::Update(deltaTime, pInput);

	if (IsOnGround() && std::abs(GetAngle()) > 0.1f)
	{
		SetAngle(0.f);
	}

	HandleParticleSystem(deltaTime);
}

void Cube::Draw() const
{
	glPushMatrix();
	{
		if (IsGravityFlipped())
		{
			glTranslatef(-GetRadius(), GetRadius(), 0.f);
		}

		else
		{
			glTranslatef(-GetRadius(), -GetRadius(), 0.f);
		}

		m_ParticleSystem.Draw();
	}
	glPopMatrix();

	GameMode::Draw();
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
		if (IsGravityFlipped())
		{
			if (GetVelocity().y > -m_TerminalVelocity)
			{
				SetVelocity(GetVelocity().x, -m_TerminalVelocity);
			}
		}

		else
		{
			if (GetVelocity().y < m_TerminalVelocity)
			{
				SetVelocity(GetVelocity().x, m_TerminalVelocity);
			}
		}

		HandleRotation(deltaTime);
	}
}

void Cube::HandleRotation(float deltaTime)
{
	SetAngle(GetAngle() + m_RotationSpeed * deltaTime * GetGravityScale());
}

void Cube::Jump()
{
	if (IsOnGround())
	{
		SetVelocity(GetVelocity().x, m_JumpPower * GetGravityScale());
		SetGrounded(false);
	}
}

void Cube::SetGravityFlipped(bool flipped)
{
	GameMode::SetGravityFlipped(flipped);

	UpdateParticleSystem();
}

void Cube::HandleParticleSystem(float deltaTime)
{
	m_ParticleSystem.Update(deltaTime);

	Vector2f particleStartPos{ GetPosition() };

	if (GetGravityScale() == -1)
	{
		particleStartPos.y -= 10.f;
	}

	m_ParticleSystem.SetStartPosition(particleStartPos);

	if (IsOnGround())
	{
		m_ParticleSystem.Play();
	}

	else
	{
		m_ParticleSystem.Pause();
	}
}

void Cube::UpdateParticleSystem()
{
	const Vector2f direction{ -1.f, 1.f };
	const Vector2f position{ GetPosition() };

	const Color4f color{ 0.f, 1.f, 0.f, 1.f };

	const float duration{ 0.3f };
	const float distance{ 50.f };
	const float frequency{ 100.f };
	float rotation{ -20.f };

	if (IsGravityFlipped())
	{
		rotation *= -1;
	}

	m_ParticleSystem = SpreadParticleSystem{ direction, position, color, duration, distance, frequency, rotation, std::abs(static_cast<int>(rotation)) * 2 };
}