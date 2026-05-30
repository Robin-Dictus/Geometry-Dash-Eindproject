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
	m_OriginalPosition.x = m_pPosition->x;
	m_OriginalPosition.y = m_pPosition->y;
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

void MoveObjectTrigger::Reset()
{
	Trigger::Reset();

	m_RefToTargetTweenX.completedTween = true;
	m_RefToTargetTweenX.tweenProgress = 0.f;
	
	m_RefToTargetTweenY.completedTween = true;
	m_RefToTargetTweenY.tweenProgress = 0.f;

	m_pPosition->x = m_OriginalPosition.x;
	m_pPosition->y = m_OriginalPosition.y;
}