#include "pch.h"
#include "JumpOrb.h"
#include "Level.h"

JumpOrb::JumpOrb(const Vector2f& position, float jumpPower)
	: JumpOrb::Orb(position, nullptr)
{
	m_JumpPower = jumpPower;
}

float JumpOrb::GetJumpPower() const
{
	return m_JumpPower;
}

void JumpOrb::ExecuteEffect()
{
	GetLevel()->GetPlayer()->Jump(m_JumpPower);
}