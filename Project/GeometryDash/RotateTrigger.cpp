#include "pch.h"
#include "RotateTrigger.h"
#include "Player.h"
#include <iostream>

RotateTrigger::RotateTrigger(float xPos, Player* pPlayer, Vector2f* rotationRef, float targetRotation, float duration)
	: Trigger(xPos, pPlayer)
	, m_pRotation{ rotationRef }
	, m_TargetRotation{ targetRotation }
	, m_Duration{ duration }
{
}

RotateTrigger::~RotateTrigger()
{
}

void RotateTrigger::Update(float deltaTime)
{
	Trigger::Update(deltaTime);

	if (!m_RefToTargetTween.IsCompleted())
	{
		m_pRotation->x = m_RefToTargetTween.Lerp(m_pRotation->x, m_RefToTargetTween.endValue, m_Duration, Ease::Linear, deltaTime);
	}
}

void RotateTrigger::Reset()
{
	Trigger::Reset();

	m_RefToTargetTween.completedTween = true;
	m_RefToTargetTween.tweenProgress = 0.f;

	m_pRotation->x = 0.f;
}

void RotateTrigger::ExecuteEffect()
{
	m_RefToTargetTween.StartLerp(m_pRotation->x, -m_TargetRotation, true);
}