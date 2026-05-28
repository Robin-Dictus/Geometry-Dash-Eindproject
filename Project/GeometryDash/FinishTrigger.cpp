#include "pch.h"
#include "FinishTrigger.h"
#include "Player.h"
#include <iostream>

FinishTrigger::FinishTrigger(float xPos, Player* pPlayer)
	: Trigger(xPos, pPlayer)
	, m_pPlayer{ pPlayer }
{
}

void FinishTrigger::Update(float deltaTime)
{
	Trigger::Update(deltaTime);

	if (!m_BezierTween.IsCompleted() && m_pPlayer->HasWon())
	{
		const Vector2f lerpPos{ m_BezierTween.LerpCubicBezier(m_Point1, m_Point2, m_Point3, Ease::Linear, m_Duration, deltaTime) };
		m_pPlayer->SetPosition(lerpPos);
	}
}

void FinishTrigger::ExecuteEffect()
{
	const Vector2f playerPos{ m_pPlayer->GetShape().center };

	m_pPlayer->Win();

	m_BezierTween.StartLerp(playerPos, true);

	const Vector2f offsetPoint1{ 10, -7 };
	const Vector2f offsetPoint2{ -9, -7 };
	const Vector2f offsetPoint3{ 14, 0 };

	m_Point1 = playerPos + (offsetPoint1 * Level::GetCellSize());
	m_Point2 = playerPos + (offsetPoint2 * Level::GetCellSize());
	m_Point3 = playerPos + (offsetPoint3 * Level::GetCellSize());
}