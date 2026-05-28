#include "pch.h"
#include "RedOrb.h"
#include "Level.h"
#include "Texture.h"
#include <iostream>

int RedOrb::m_NumInstances{};

RedOrb::RedOrb(const Vector2f& position, Texture* texture, Level* pLevel)
	: RedOrb::JumpOrb(position, pLevel, texture)
{
	++m_NumInstances;
	
	m_pTexture = texture;

	SetTargetHeight(m_TargetHeight, 3.1f, 3.9f);

	const Color4f redOrange{ 1.f, 0.5f, 0.f, 1.f };
	GetParticleSystem().SetColor(redOrange);
}

RedOrb::~RedOrb()
{
}