#include "pch.h"
#include "BlueOrb.h"
#include "Level.h"
#include "Texture.h"
#include "Player.h"
#include <iostream>

int BlueOrb::m_NumInstances{};
Texture* BlueOrb::m_pTexture{ nullptr };

BlueOrb::BlueOrb(const Vector2f& position, Texture* texture, Level* level)
	: BlueOrb::JumpOrb(position, 450.f)
{
	m_pTexture = texture;
	SetLevel(level);
	++m_NumInstances;
	m_pPlayer = GetLevel()->GetPlayer();
}

BlueOrb::~BlueOrb()
{
	--m_NumInstances;

	if (m_NumInstances == 0)
	{
		delete m_pTexture;
	}
}

void BlueOrb::ExecuteEffect()
{
	m_pPlayer->SetGravityFlipped(!m_pPlayer->IsGravityFlipped());
	int direction{ -1 };

	if (m_pPlayer->IsGravityFlipped())
	{
		direction = 1;
	}

	m_pPlayer->Jump(GetJumpPower() * direction);
}