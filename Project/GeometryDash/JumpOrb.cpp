#include "pch.h"
#include "JumpOrb.h"
#include "Level.h"
#include "Texture.h"
#include "GameMode.h"

JumpOrb::JumpOrb(const Vector2f& position, Level* pLevel, Texture* pTexture)
	: JumpOrb::Orb(position, pTexture)
{
	SetLevel(pLevel);
}

void JumpOrb::SetTargetHeight(float power, float spiderPower, float robotPower)
{
	const float gravityStrength{ GameMode::GetGravityStrength() };
	const float pixelSize{ Level::GetCellSize() };

	m_JumpPower = std::sqrt(2.f * gravityStrength * power * pixelSize);
	m_JumpPowerCube = m_JumpPower;
	m_JumpPowerSpider = std::sqrt(2.f * gravityStrength * spiderPower * pixelSize);
	m_JumpPowerRobot = std::sqrt(2.f * gravityStrength * robotPower * pixelSize);
}

float JumpOrb::GetJumpPower() const
{
	return m_JumpPower;
}

void JumpOrb::ExecuteEffect()
{
	GetLevel()->GetPlayer()->Jump(m_JumpPower);
}