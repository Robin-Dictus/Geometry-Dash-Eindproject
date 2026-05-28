#include "pch.h"
#include "BlueOrb.h"
#include "Level.h"
#include "Texture.h"
#include "Player.h"
#include <iostream>

int BlueOrb::m_NumInstances{};
Texture* BlueOrb::m_pTexture{ nullptr };

BlueOrb::BlueOrb(const Vector2f& position, Texture* texture, Level* level)
	: BlueOrb::JumpOrb(position, level, texture)
{
	m_pTexture = texture;
	SetLevel(level);
	SetTargetHeight(m_TargetHeight, m_TargetHeight, m_TargetHeight);
	++m_NumInstances;
	m_pPlayer = GetLevel()->GetPlayer();

	const Color4f cyan{ 0.f, 1.f, 1.f, 1.f };
	GetParticleSystem().SetColor(cyan);
}

BlueOrb::~BlueOrb()
{
}

void BlueOrb::ExecuteEffect()
{
	m_pPlayer->SetGravityFlipped(!m_pPlayer->IsGravityFlipped());
	m_pPlayer->Jump(-GetJumpPower());
	
	m_pPlayer->GetCurrentGameMode()->BlockJumpOnHold();
}