#include "pch.h"
#include "GreenOrb.h"
#include "Level.h"
#include "Texture.h"
#include "Player.h"
#include <iostream>

GreenOrb::GreenOrb(const Vector2f& position, Texture* texture, Level* level)
	: GreenOrb::JumpOrb(position, level, texture)
{
	m_pTexture = texture;

	SetTargetHeight(m_TargetHeight, 1.7f, 2.4f);
	SetTexture(m_pTexture);
	
	const Color4f green{ 0.f, 1.f, 0.f, 1.f };
	GetParticleSystem().SetColor(green);
}

void GreenOrb::ExecuteEffect()
{
	Player* player{ GetLevel()->GetPlayer()};

	player->SetGravityFlipped(!player->IsGravityFlipped());
	player->Jump(GetJumpPower());
}