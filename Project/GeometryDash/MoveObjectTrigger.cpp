#include "pch.h"
#include "MoveObjectTrigger.h"
#include "Player.h"
#include <iostream>

MoveObjectTrigger::MoveObjectTrigger(float xPos, Player* pPlayer, Vector2f* positionRef, const Vector2f& targetPosition, float duration)
	: Trigger(xPos, pPlayer)
	, m_pPosition{ positionRef }
	, m_TargetPosition{ targetPosition }
	, m_Duration{ duration }
{
}

MoveObjectTrigger::~MoveObjectTrigger()
{
}

void MoveObjectTrigger::Update(float deltaTime)
{
	Trigger::Update(deltaTime);
	if (!m_RefToTargetTweenX.IsCompleted())
	{
		m_pPosition->x = m_RefToTargetTweenX.Lerp(m_pPosition->x, m_RefToTargetTweenX.endValue, m_Duration, Ease::Linear, deltaTime);
	}

	if (!m_RefToTargetTweenY.IsCompleted())
	{
		m_pPosition->y = m_RefToTargetTweenY.Lerp(m_pPosition->y, m_RefToTargetTweenY.endValue, m_Duration, Ease::Linear, deltaTime);
	}
}

void MoveObjectTrigger::ExecuteEffect()
{
	m_RefToTargetTweenX.StartLerp(m_pPosition->x, m_TargetPosition.x, true);
	m_RefToTargetTweenY.StartLerp(m_pPosition->y, m_TargetPosition.y, true);
}