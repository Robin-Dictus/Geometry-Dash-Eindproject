#include "pch.h"
#include "YellowOrb.h"
#include "Level.h"
#include "Texture.h"
#include <iostream>

YellowOrb::YellowOrb(const Vector2f& position, Texture* texture, Level* pLevel)
	: YellowOrb::JumpOrb(position, pLevel, texture)
{
	const Color4f yellow{ 1.f, 1.f, 0.f, 1.f };
	GetParticleSystem().SetColor(yellow);

	SetTargetHeight(m_TargetHeight, 1.7f, 2.f);
}

YellowOrb::~YellowOrb()
{
}