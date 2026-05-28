#include "pch.h"
#include "BackgroundColorTrigger.h"
#include "Player.h"
#include "Background.h"

BackgroundColorTrigger::BackgroundColorTrigger(float xPosition, Player* pPlayer, Background* pBackground, float duration, const Color4f& targetColor)
	: Trigger(xPosition, pPlayer)
{
	m_pBackground = pBackground;
	m_Duration = duration;
	m_TargetColor = targetColor;
}

void BackgroundColorTrigger::ExecuteEffect()
{
	m_pBackground->SetThemeColor(m_TargetColor, m_Duration);
}