#include "pch.h"
#include "Background.h"
#include "Player.h"
#include "Texture.h"
#include "utils.h"
#include "Level.h"
#include <iostream>

Vector2f Background::m_Position{ 0.f, 0.f };

Background::Background(Player* pPlayer, Texture* pTexture)
	: m_pPlayer{ pPlayer }
	, m_pTexture{ pTexture }
{
	m_CurrentColor = Level::GetColor();
}

Background::~Background()
{
	delete m_pTexture;
}

void Background::Draw() const
{
	const Rectf drawRect
	{
		0.f,
		0.f,
		2000.f,
		500.f
	};

	m_pTexture->Draw(m_Position, drawRect, m_CurrentColor);
}

void Background::SetThemeColor(const Color4f& targetColor, float duration)
{
	m_Duration = duration;

	m_ColorTweenR.StartLerp(m_CurrentColor.r, targetColor.r, true);
	m_ColorTweenG.StartLerp(m_CurrentColor.g, targetColor.g, true);
	m_ColorTweenB.StartLerp(m_CurrentColor.b, targetColor.b, true);
}

void Background::Reset()
{
	m_Position.x = 0.f;
}

void Background::Update(float deltaTime)
{
	m_Speed = -m_pPlayer->GetSpeed() * m_SpeedScale;

	m_Position.x += m_Speed * deltaTime;

	if (m_Position.x <= m_MaxPositionX)
	{
		std::cout << "Teleported!\n";
		m_Position.x = m_TeleportPositionX;
	}

	if (!m_ColorTweenR.IsCompleted())
	{
		const float newRed{ m_ColorTweenR.Lerp(m_CurrentColor.r, m_ColorTweenR.endValue, m_Duration, Ease::InSine, deltaTime) };
		const float newGreen{ m_ColorTweenG.Lerp(m_CurrentColor.g, m_ColorTweenG.endValue, m_Duration, Ease::InSine, deltaTime) };
		const float newBlue{ m_ColorTweenB.Lerp(m_CurrentColor.b, m_ColorTweenB.endValue, m_Duration, Ease::InSine, deltaTime) };

		m_CurrentColor.r = newRed;
		m_CurrentColor.g = newGreen;
		m_CurrentColor.b = newBlue;

		Level::SetColor(m_CurrentColor);
	}
}