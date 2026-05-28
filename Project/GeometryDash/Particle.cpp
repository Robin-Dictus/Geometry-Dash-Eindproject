#include "pch.h"
#include "Particle.h"
#include <iostream>

Particle::Particle(const Vector2f& direction, const Vector2f& startPos, float duration, const Color4f& color, float length, bool reversing)
	: m_Direction{ direction }
	, m_StartPosition{ startPos }
	, m_Position{ startPos }
	, m_Duration{ duration }
	, m_Color{ color }
	, m_Length{ length }
	, m_Reversing{ reversing }
{
	const int maxValue{ 11 };
	const int minValue{ 3 };

	m_PositionTween.endPosition = m_StartPosition + (m_Direction.Normalized() * m_Length);
	m_StartSize = static_cast<float>(rand() % (maxValue - minValue) + minValue);

	m_Size = m_StartSize;

	if (m_Reversing)
	{
		m_Color.a = 0.f;
	}

	m_PositionTween.StartLerp(startPos, true);

	if (m_Reversing)
	{
		m_ScaleTween.StartLerp(0.f, m_StartSize, true);
	}
	else
	{
		m_ScaleTween.StartLerp(m_StartSize, 0.f, true);
	}
}

Particle& Particle::operator=(const Particle& other)
{
	if (&other != this)
	{
		m_Direction = other.m_Direction;
		m_StartPosition = other.m_StartPosition;
		m_Position = other.m_Position;
		m_Duration = other.m_Duration;
		m_Length = other.m_Length;
		m_Color = other.m_Color;
		m_Size = other.m_Size;
		m_PositionTween = other.m_PositionTween;
		m_Reversing = other.m_Reversing;
	}

	return *this;
}

void Particle::Draw() const
{
	utils::SetColor(m_Color);
	utils::FillRect(m_Position, m_Size, m_Size);
}

void Particle::Update(float deltaTime)
{
	if (IsVisible())
	{
		if (!m_PositionTween.IsCompleted())
		{
			m_Position = m_PositionTween.Lerp(m_Position, m_PositionTween.endPosition, m_Duration, Ease::Linear, deltaTime);
		}

		int direction{ 1 };

		if (m_Reversing)
		{
			direction = -1;
		}

		m_Color.a -= deltaTime / m_Duration * direction;
		m_Size -= deltaTime / (m_Duration / m_StartSize);
	}
}

Vector2f Particle::GetPosition() const
{
	return m_Position;
}

bool Particle::IsVisible() const
{
	
	if (m_Reversing)
	{
		return m_Color.a < 0.9f;
	}
	return m_Color.a > 0.1f;
}