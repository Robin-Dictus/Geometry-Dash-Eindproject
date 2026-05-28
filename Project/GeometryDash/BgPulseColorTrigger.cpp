#include "pch.h"
#include "BgPulseColorTrigger.h"
#include "Background.h"
#include "Level.h"
#include <iostream>

BgPulseColorTrigger::BgPulseColorTrigger(float xPos, Player* pPlayer, Background* pBackground, float fadeInTime, float holdTime, float fadeOutTime, const HSV4f& pulseHsv, bool addsHsv)
	: Trigger(xPos, pPlayer)
	, m_pBackground{ pBackground }
	, m_FadeInTime{ fadeInTime }
	, m_HoldTime{ holdTime }
	, m_FadeOutTime{ fadeOutTime }
	, m_PulseHsv{ pulseHsv }
	, m_PulseColor{ m_PulseHsv.HsvToColor() }
	, m_AddsHsv{ addsHsv }
{
}

BgPulseColorTrigger::BgPulseColorTrigger(float xPos, Player* pPlayer, Background* pBackground, float fadeInTime, float holdTime, float fadeOutTime, const Color4f& pulseColor, bool addsHsv)
	: Trigger(xPos, pPlayer)
	, m_pBackground{ pBackground }
	, m_FadeInTime{ fadeInTime }
	, m_HoldTime{ holdTime }
	, m_FadeOutTime{ fadeOutTime }
	, m_PulseHsv{ 0.f, 0.f, 0.f }
	, m_PulseColor{ pulseColor }
	, m_AddsHsv{ addsHsv }
{
}

void BgPulseColorTrigger::Update(float deltaTime)
{
	Trigger::Update(deltaTime);
	HandlePulsingState(deltaTime);
}

void BgPulseColorTrigger::Reset()
{
	Trigger::Reset();

	m_FadeInTween.completedTween = true;
	
	m_FadeOutTween.completedTween = true;
	
	m_FadeInTween.tweenProgress = 0.f;
	
	m_FadeOutTween.tweenProgress = 0.f;
	
	m_HoldTimer = 0.f;
	m_HasToHold = false;

	m_pBackground->SetPulsing(false);
}

void BgPulseColorTrigger::ExecuteEffect()
{
	m_OriginalColor = m_pBackground->GetBaseColor();
	m_Color = m_OriginalColor;

	if (m_PulseHsv != HSV4f::ZeroHSV())
	{
		HSV4f newHsv{};

		if (m_AddsHsv)
		{
			newHsv.hue = m_PulseHsv.ColorToHsv(m_OriginalColor).hue + m_PulseHsv.hue;
			newHsv.saturation = m_PulseHsv.ColorToHsv(m_OriginalColor).saturation + m_PulseHsv.saturation;
			newHsv.value = m_PulseHsv.ColorToHsv(m_OriginalColor).value + m_PulseHsv.value;
		}

		else
		{
			newHsv.hue = m_PulseHsv.ColorToHsv(m_OriginalColor).hue * m_PulseHsv.hue;
			newHsv.saturation = m_PulseHsv.ColorToHsv(m_OriginalColor).saturation * m_PulseHsv.saturation;
			newHsv.value = m_PulseHsv.ColorToHsv(m_OriginalColor).value * m_PulseHsv.value;
		}

		m_PulseColor = newHsv.HsvToColor();
	}
	
	m_FadeInTween.StartLerp(m_OriginalColor, true);
	
	m_HoldTimer = 0.f;
	m_HasToHold = (m_HoldTime > 0.f);

	m_pBackground->SetPulsing(true);

	m_HasTriggered = true;
}

void BgPulseColorTrigger::HandlePulsingState(float deltaTime)
{
	if (m_HasTriggered)
	{
		if (!m_FadeInTween.IsCompleted())
		{
			m_Color = m_FadeInTween.Lerp(m_Color, m_PulseColor, m_FadeInTime, Ease::Linear, deltaTime);
			Level::SetColor(m_Color);
		}
		else if (m_HasToHold)
		{
			m_HoldTimer += deltaTime;
			if (m_HoldTimer >= m_HoldTime)
			{
				m_HasToHold = false;
				m_FadeOutTween.StartLerp(m_PulseColor, true);
			}
			Level::SetColor(m_Color);
		}
		else if (!m_FadeOutTween.IsCompleted())
		{
			Color4f endColor{ m_pBackground->GetBaseColor() };
			m_Color = m_FadeOutTween.Lerp(m_Color, endColor, m_FadeOutTime, Ease::Linear, deltaTime);
			Level::SetColor(m_Color);
		}

		else if (m_FadeOutTween.IsCompleted())
		{
			m_HasTriggered = false;
			m_pBackground->SetPulsing(false);
		}
	}
	
}