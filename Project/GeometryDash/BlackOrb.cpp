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

	const Color4f white{ 1.f, 1.f, 1.f, 1.f };
	GetParticleSystem().SetColor(white);
}

BlackOrb::~BlackOrb()
{
}

void BlackOrb::ExecuteEffect()
{
	Player* player{ GetLevel()->GetPlayer()};

	player->SetVelocity(player->GetSpeed(), player->GetTerminalVelocity());
}