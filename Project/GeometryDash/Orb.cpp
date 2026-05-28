#include "pch.h"
#include "Orb.h"
#include "Sprite.h"
#include "utils.h"
#include "Level.h"
#include "Camera.h"
#include "Texture.h"
#include <iostream>

float Orb::m_Radius{};

#pragma region Init + end

Orb::Orb(const Vector2f& position, Texture* texture)
	: m_Position{ position }
	, m_pTexture{ texture }
{
	const Vector2f  direction{ 1.f, 1.f };
	const Vector2f  startPos{ position.x + Level::GetCellSize() / 2.f, position.y + Level::GetCellSize() / 2.f }; // offset van deze positie
	const Color4f   color{ 1.f, 0.f, 1.f, 1.f };
	const float     duration{ 0.5f };
	const float     length{ 50.f };
	const float     frequency{ 75.f }; // particles / sec
	
	m_ParticleSystem = RoundParticleSystem
	{ 
		direction,
		startPos,
		color,
		duration,
		length,
		frequency
	};

	m_Radius = Level::GetCellSize();
}

Orb::~Orb()
{
}

#pragma endregion Init + end

void Orb::Reset()
{
	m_IsTriggered = false;
}

#pragma region Getters

Vector2f Orb::GetPosition() const
{
	return m_Position;
}

#pragma endregion Getters

#pragma region Setters

void Orb::SetPosition(const Vector2f& position)
{
	m_Position = position;
}

void Orb::SetInput(Input* input)
{
}

#pragma endregion Setters

#pragma region Running logic

void Orb::Draw() const
{
	DrawParticles();

	glPushMatrix();
	{
		glTranslatef(m_Position.x + m_Radius / 2, m_Position.y + m_Radius / 2, 0.f);

		glRotatef(-m_CurrentAngle, 0.f, 0.f, 1.f);

		glTranslatef(-m_Radius / 2, -m_Radius / 2, 0.f);

		const Rectf drawRect
		{
			0.f,
			0.f,
			m_Radius,
			m_Radius
		};

		m_pTexture->Draw(drawRect);
	}

	glPopMatrix();
}

void Orb::Update(float deltaTime)
{
	HandleInput();

	UpdateRotation(deltaTime);

	m_ParticleSystem.Update(deltaTime);
}

void Orb::DrawParticles() const
{
	glPushMatrix();
	{
		glTranslatef(m_Position.x + m_Radius / 2, m_Position.y + m_Radius / 2, 0.f);

		glRotatef(m_CurrentAngle, 0.f, 0.f, 1.f);

		glTranslatef(-m_Radius / 2, -m_Radius / 2, 0.f);

		glTranslatef(-m_Position.x, -m_Position.y, 0.f);
		m_ParticleSystem.Draw();
	}
	glPopMatrix();

}

void Orb::UpdateRotation(float deltaTime)
{
	m_CurrentAngle += m_RotationSpeed * deltaTime;
}

void Orb::ExecuteEffect()
{
}

RoundParticleSystem& Orb::GetParticleSystem()
{
	return m_ParticleSystem;
}

void Orb::SetTexture(Texture* texture)
{
	m_pTexture = texture;
}

void Orb::SetLevel(Level* level)
{
	m_pLevel = level;
}

Texture* Orb::GetTexture() const
{
	return m_pTexture;
}

Level* Orb::GetLevel() const
{
	return m_pLevel;
}

void Orb::DeleteTexture()
{
	delete m_pTexture;
}

void Orb::HandleInput()
{
    const Circlef shape
    {
        m_Position.x + m_Radius / 2,
        m_Position.y + m_Radius / 2,
        m_Radius / 2
    };
	
	Player* player{ m_pLevel->GetPlayer() };

	const float radius{ player->GetCurrentGameMode()->GetRadius() };

	const Rectf playerRect
	{
		player->GetShape().center.x - radius,
		player->GetShape().center.y - radius,
		radius * 2,
		radius * 2
	};

	bool isOverlapping{ utils::IsOverlapping(playerRect, shape) };
	bool isButtonDown{ player->ReleasedJumpKeyMidAir() && player->IsHoldingJumpKey() };

    if (isOverlapping && isButtonDown && !m_IsTriggered)
    {
		player->GetCurrentGameMode()->SetHavingEffect(true);
        m_IsTriggered = true;
        ExecuteEffect();
		
		player->ResetJumpKeyPressed();
    }
}

#pragma endregion Running logic