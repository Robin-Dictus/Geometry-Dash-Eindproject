#include "pch.h"
#include "Background.h"
#include "Player.h"
#include "Texture.h"
#include "Camera.h"
#include "utils.h"
#include "Level.h"
#include <iostream>

Color4f Background::m_CurrentColor{ 1.f, 1.f, 1.f, 1.f };
Color4f Background::m_BaseColor{ 1.f, 1.f, 1.f, 1.f };
Vector2f Background::m_Position{ 0.f, -30.f };

Tween Background::m_ColorTween{};

Background::Background(Player* pPlayer, Texture* pTexture)
	: m_pPlayer{ pPlayer }
	, m_pTexture{ pTexture }
{
	m_CurrentColor = Level::GetColor();
	m_BaseColor = m_CurrentColor;

	m_MaxPositionX = -Camera::GetScreenWidth();
}

Background::~Background()
{
	delete m_pTexture;
}

void Background::Draw() const
{
	glPushMatrix();
	{
		glScalef(m_Scale, m_Scale, 1.f);

		const Rectf srcRect
		{
			0.f,
			0.f,
			Camera::GetScreenWidth() * 2,
			Camera::GetScreenHeight()
		};

		const Rectf drawRect
		{
			m_Position.x,
			m_Position.y,
			Camera::GetScreenWidth() * 2,
			Camera::GetScreenHeight()
		};

		m_pTexture->Draw(drawRect, srcRect, Level::GetColor());
	}
	glPopMatrix();
}

void Background::SetThemeColor(const Color4f& targetColor, float duration)
{
	m_Duration = duration;

	m_ColorTween.StartLerp(m_CurrentColor, targetColor, true);
}

void Background::Reset()
{
	m_CurrentColor = Level::GetColor();

	m_ColorTween.completedTween = false;
	m_ColorTween.tweenProgress = 0.f;
	
	m_Position.x = 0.f;
}

void Background::Update(float deltaTime)
{
	m_Speed = -m_pPlayer->GetSpeed() * (1 / m_SpeedScale);

	m_Position.x += m_Speed * deltaTime;

	if (m_Position.x <= m_MaxPositionX)
	{
		m_Position.x = m_TeleportPositionX;
	}

	if (!m_ColorTween.IsCompleted())
	{
		m_CurrentColor = m_ColorTween.Lerp(m_CurrentColor, m_ColorTween.endColor, m_Duration, Ease::Linear, deltaTime);
	
		if (!m_IsPulsing)
		{
			Level::SetColor(m_CurrentColor);
			m_BaseColor = m_CurrentColor;
		}
	}
	else
	{
		if (!m_IsPulsing)
		{
			Level::SetColor(m_CurrentColor);
			m_BaseColor = m_CurrentColor;
		}
	}
}

Color4f Background::GetCurrentColor()
{
	return m_CurrentColor;
}

Color4f Background::GetBaseColor()
{
	return m_BaseColor;
}

bool Background::IsPulsing() const
{
	return m_IsPulsing;
}

void Background::SetPulsing(bool isPulsing)
{
	m_IsPulsing = isPulsing;
}