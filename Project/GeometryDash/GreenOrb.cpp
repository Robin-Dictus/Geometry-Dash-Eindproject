#include "pch.h"
#include "GreenOrb.h"
#include "Level.h"
#include "Texture.h"
#include "Player.h"
#include <iostream>

int GreenOrb::m_NumInstances{};

GreenOrb::GreenOrb(const Vector2f& position, Texture* texture, Level* level)
	: GreenOrb::JumpOrb(position, 450.f)
{
	SetLevel(level);
	m_pTexture = texture;
	++m_NumInstances;
}

GreenOrb::~GreenOrb()
{
	--m_NumInstances;

	if (m_NumInstances == 0)
	{
		delete m_pTexture;
	}
}

void GreenOrb::ExecuteEffect()
{
	Player* player{ GetLevel()->GetPlayer()};

	player->SetGravityFlipped(!player->IsGravityFlipped());
	int direction{ 1 };

	if (player->IsGravityFlipped())
	{
		direction = -1;
	}

	player->Jump(GetJumpPower() * direction);
}