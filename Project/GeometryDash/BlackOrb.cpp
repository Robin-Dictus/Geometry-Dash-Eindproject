#include "pch.h"
#include "BlackOrb.h"
#include "Level.h"
#include "Texture.h"
#include <iostream>

int BlackOrb::m_NumInstances{};

BlackOrb::BlackOrb(const Vector2f& position, Texture* texture, Level* level)
	: BlackOrb::Orb(position, texture)
{
	SetTexture(texture);
	SetLevel(level);
	++m_NumInstances;
}

BlackOrb::~BlackOrb()
{
	--m_NumInstances;

	if (m_NumInstances == 0)
	{
		DeleteTexture();
	}
}

void BlackOrb::ExecuteEffect()
{
	Player* player{ GetLevel()->GetPlayer()};

	player->SetVelocity(player->GetSpeed(), player->GetTerminalVelocity());
}