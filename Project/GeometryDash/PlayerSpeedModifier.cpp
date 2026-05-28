#include "pch.h"
#include "PlayerSpeedModifier.h"

PlayerSpeedModifier::PlayerSpeedModifier(const Vector2f& position, Player* pPlayer, Player::SpeedState speed, Texture* pTexture)
	: PlayerSpeedModifier(position, pPlayer, speed, pTexture, 0.f)
{
}

PlayerSpeedModifier::PlayerSpeedModifier(const Vector2f& position, Player* pPlayer, Player::SpeedState speed, Texture* pTexture, float rotation)
	: m_Position{ position }
	, m_pPlayer{ pPlayer }
	, m_Speed{ speed }
	, m_pTexture{ pTexture }
	, m_Rotation{ rotation }
{
	m_Rect = GetRect();
}


void PlayerSpeedModifier::Draw() const
{
	glPushMatrix();
	{
		const Rectf rect{ GetRect() };

		const float centerX{ rect.left + rect.width / 2.f };
		const float centerY{ rect.bottom + rect.height / 2.f };

		glTranslatef(centerX, centerY, 0.f);
		
		glRotatef(-m_Rotation, 0.f, 0.f, 1.f);

		const Rectf drawRect
		{
			-rect.width / 2.f,
			-rect.height / 2.f,
			rect.width,
			rect.height
		};

		m_pTexture->Draw(drawRect);
	}
	glPopMatrix();
}

void PlayerSpeedModifier::Update()
{
	if (IsCollidingWithPlayer())
	{
		ChangeSpeed();
	}
}

bool PlayerSpeedModifier::IsCollidingWithPlayer() const
{
	return utils::IsOverlapping(m_Rect, m_pPlayer->GetShape());
}

void PlayerSpeedModifier::ChangeSpeed()
{
	m_pPlayer->ChangeSpeed(m_Speed);
}

Rectf PlayerSpeedModifier::GetRect() const
{
	const float width{ m_pTexture->GetWidth() };
	const float height{ m_pTexture->GetHeight() };

	const float aspectRatio{ width / height };

	const float targetHeight{ 150.f };

	const Rectf drawRect
	{
		m_Position.x,
		m_Position.y,
		width * aspectRatio,
		targetHeight
	};

	return drawRect;
}