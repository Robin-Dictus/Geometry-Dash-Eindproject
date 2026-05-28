#include "pch.h"
#include "Trigger.h"
#include "Player.h"

Trigger::Trigger(float xPosition, Player* pPlayer)
	: m_PositionX{ xPosition }
	, m_pPlayer{ pPlayer }
{
}

void Trigger::Update(float deltaTime)
{
	const float playerBoundsX{ m_pPlayer->GetShape().center.x + m_pPlayer->GetShape().radius };

	if (playerBoundsX >= m_PositionX && !m_Activated)
	{
		ExecuteEffect();
		m_Activated = true;
	}
}

void Trigger::Draw() const
{
	/*const Rectf drawRect
	{
		m_PositionX,
		0.f,-
		5.f,
		500.f
	};

	utils::SetColor(Color4f{ 1.f, 1.f, 0.f, 1.f });
	utils::DrawRect(drawRect);*/
}

void Trigger::Reset()
{
	m_Activated = false;
}