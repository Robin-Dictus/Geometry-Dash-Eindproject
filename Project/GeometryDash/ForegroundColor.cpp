#include "pch.h"
#include "ForegroundColor.h"

ForegroundColor::ForegroundColor(const Color4f& color, int id)
	: m_DefaultColor{ color }
	, m_DrawColor{ color }
	, m_CurrentColor{ color }
	, m_Id{ id }
{
}

Color4f ForegroundColor::GetBaseColor()
{
	return m_DefaultColor;
}

Color4f ForegroundColor::GetColor()
{
	return m_CurrentColor;
}

Color4f ForegroundColor::GetDrawColor()
{
	return m_DrawColor;
}

void ForegroundColor::Reset()
{
	m_CurrentColor = m_DefaultColor;
	m_DrawColor = m_CurrentColor;
}

void ForegroundColor::Update(float deltaTime)
{
	if (!m_ColorTween.IsCompleted())
	{
		m_CurrentColor = m_ColorTween.Lerp(m_CurrentColor, m_ColorTween.endColor, m_Duration, Ease::Linear, deltaTime);

		if (!m_IsPulsing)
		{
			m_DrawColor = m_CurrentColor;

			m_DefaultColor = m_CurrentColor;
		}
	}
}

void ForegroundColor::SetColor(const Color4f& color)
{
	m_DrawColor = color;
}

int ForegroundColor::GetId() const
{
	return m_Id;
}

bool ForegroundColor::IsPulsing() const
{
	return m_IsPulsing;
}

void ForegroundColor::SetPulsing(bool isPulsing)
{
	m_IsPulsing = isPulsing;
}

void ForegroundColor::SetThemeColor(const Color4f& targetColor, float duration)
{
	m_Duration = duration;

	m_ColorTween.StartLerp(m_CurrentColor, targetColor, true);
}