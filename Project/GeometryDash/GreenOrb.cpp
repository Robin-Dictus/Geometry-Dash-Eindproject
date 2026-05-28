#include "pch.h"
#include "GreenOrb.h"
#include "Level.h"
#include "Texture.h"
#include "Player.h"
#include <iostream>

int GreenOrb::m_NumInstances{};

GreenOrb::GreenOrb(const Vector2f& position, Texture* texture, Level* level)
	: GreenOrb::JumpOrb(position, level, texture)
{
	m_pTexture = texture;

	SetTargetHeight(m_TargetHeight, 1.7f, 2.4f);
	SetTexture(m_pTexture);
	++m_NumInstances;

	const Color4f green{ 0.f, 1.f, 0.f, 1.f };
	GetParticleSystem().SetColor(green);
}

GreenOrb::~GreenOrb()
{
}

void GreenOrb::ExecuteEffect()
{
	Player* player{ GetLevel()->GetPlayer()};

	player->SetGravityFlipped(!player->IsGravityFlipped());
	player->Jump(GetJumpPower());
}