#include "pch.h"
#include "DashOrbGrav.h"
#include "Level.h"
#include "Player.h"
#include "Sprite.h"

DashOrbGrav::DashOrbGrav(const Vector2f& position, Texture* texture, Level* pLevel, Sprite* animation)
	: DashOrb(position, texture, pLevel, animation)
{
	const Color4f magenta{ 1.f, 0.f, 1.f, 1.f };
	GetParticleSystem().SetColor(magenta);
}

void DashOrbGrav::Update(float deltaTime)
{
	if (GetPlayer()->ReleasedJumpKey() && IsDashing())
	{
		GetPlayer()->SetGravityFlipped(true);
	}

	DashOrb::Update(deltaTime);
}