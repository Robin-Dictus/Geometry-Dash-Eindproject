#include "pch.h"
#include "PurpleOrb.h"
#include "Level.h"
#include "Texture.h"
#include <iostream>

int PurpleOrb::m_NumInstances{};

PurpleOrb::PurpleOrb(const Vector2f& position, Texture* texture, Level* pLevel)
	: PurpleOrb::JumpOrb(position, pLevel, texture)
{
	m_pTexture = texture;
	SetTargetHeight(m_TargetHeight, 0.9f, 1.3f);
	++m_NumInstances;

	const Color4f magenta{ 1.f, 0.f, 1.f, 1.f };
	GetParticleSystem().SetColor(magenta);
}

PurpleOrb::~PurpleOrb()
{
}