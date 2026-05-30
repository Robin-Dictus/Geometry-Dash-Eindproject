#include "pch.h"
#include "Pad.h"
#include "Camera.h"
#include "GameMode.h"
#include "utils.h"
#include <iostream>

Pad::Pad(const Vector2f& position, Level* level, Texture* texture, bool flipped)
	: m_Position{ position }
	, m_pLevel{ level }
	, m_pTexture{ texture }
	, m_Flipped{ flipped }
{
	m_PixelSize = Level::GetCellSize();

	SetFlipped(flipped);
}

Pad::Pad(float x, float y, Level* level, Texture* texture)
	: Pad(Vector2f{ x, y }, level, texture)
{

}

void Pad::SetTargetHeight(float power, float spiderPower, float robotPower)
{
	const float gravityStrength{ GameMode::GetGravityStrength() };
	const float tileSize{ Level::GetCellSize() };

	m_TargetHeight = power;

	m_JumpPower = std::sqrt(2.f * gravityStrength * m_TargetHeight * tileSize);
	m_JumpPowerCube = m_JumpPower;
	m_JumpPowerSpider = std::sqrt(2.f * gravityStrength * spiderPower * tileSize);
	m_JumpPowerRobot = std::sqrt(2.f * gravityStrength * robotPower * tileSize);
}

void Pad::Draw() const
{
	m_ParticleSystem.Draw();
	glPushMatrix();
	{
		Rectf bounds{ GetBounds() };

		if (m_Flipped)
		{
			bounds.bottom += Level::GetCellSize();

			glScalef(1.f, -1.f, 1.f);
			glTranslatef(0.f, -GetBounds().bottom * 2 - Level::GetCellSize(), 0.f);
		}

		m_pTexture->Draw(bounds);
	}

	glPopMatrix();
}

void Pad::Update(float deltaTime)
{
	Player* player{ m_pLevel->GetPlayer() };
	const float radius{ player->GetCurrentGameMode()->GetRadius() };

	const Rectf playerRect
	{
		player->GetShape().center.x - radius,
		player->GetShape().center.y - radius,
		radius * 2,
		radius * 2
	};

	const Rectf padRect{ GetBounds() };

	if (utils::IsOverlapping(padRect, playerRect))
	{
		if (!m_Overlapped && !player->IsHavingOrbEffect())
		{
			player->GetCurrentGameMode()->SetHavingEffect(true);
			ExecuteEffect();
			m_Overlapped = true;
		}
	}

	else
	{
		m_Overlapped = false;
	}

	m_ParticleSystem.Update(deltaTime);
}

void Pad::ChangeColor(const Color4f& color)
{
	m_Color = color;
}

float Pad::GetJumpPower() const
{
	return m_JumpPower;
}

void Pad::SetFlipped(bool flipped)
{
	m_Flipped = flipped;
}

void Pad::CreateParticleSystem()
{
	Vector2f direction{ 0.f, 1.f };
	Vector2f pos{ m_Position };

	if (m_Flipped)
	{
		direction.y = -1.f;
		pos.y += m_PixelSize;
	}

	const float duration{ 0.5f };
	const float length{ m_PixelSize * 2.5f };
	const float frequency{ 60.f };

	m_ParticleSystem = StraightParticleSystem{ direction, pos, m_Color, duration, length, frequency };
}

void Pad::ExecuteEffect()
{
	Player* pPlayer{ m_pLevel->GetPlayer() };

	switch (pPlayer->GetCurrentMode())
	{
	case Player::Mode::Cube:
		pPlayer->Jump(m_JumpPowerCube);
		break;

	case Player::Mode::Spider:
		pPlayer->Jump(m_JumpPowerSpider);
		break;

	case Player::Mode::Robot:
		pPlayer->Jump(m_JumpPowerRobot);
		break;
	}
}

Level* Pad::GetLevel() const
{
	return m_pLevel;
}

Rectf Pad::GetBounds() const
{
	const float aspectRatio{ m_pTexture->GetWidth() / m_pTexture->GetHeight() };

	Rectf bounds
	{
		m_Position.x,
		m_Position.y,
		m_PixelSize,
		m_PixelSize / aspectRatio
	};

	if (m_Flipped)
	{
		bounds.bottom += Level::GetCellSize();
	}

	return bounds;
}