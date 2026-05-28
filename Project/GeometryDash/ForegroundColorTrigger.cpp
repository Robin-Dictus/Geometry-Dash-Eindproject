#include "pch.h"
#include "ForegroundColorTrigger.h"
#include "ForegroundColor.h"

ForegroundColorTrigger::ForegroundColorTrigger(float xPosition, Player* pPlayer, float duration, const Color4f& targetColor, ForegroundColor* pForeground)
	: Trigger(xPosition, pPlayer)
{
	m_Duration = duration;
	m_TargetColor = targetColor;
	m_pForegroundColor = pForeground;
}

void ForegroundColorTrigger::ExecuteEffect()
{
	m_pForegroundColor->SetThemeColor(m_TargetColor, m_Duration);
}