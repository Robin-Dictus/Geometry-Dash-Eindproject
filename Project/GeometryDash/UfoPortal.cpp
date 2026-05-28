#include "pch.h"
#include "UfoPortal.h"

int UfoPortal::m_NUMINSTANCES{};

UfoPortal::UfoPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Ufo)
{
	++m_NUMINSTANCES;
	GetParticleSystem().SetColor(Color4f{ 0.66f, 0.66f, 0.f, 1.f });
}

UfoPortal::~UfoPortal()
{
}

UfoPortal& UfoPortal::operator=(UfoPortal& other)
{
	return other;
}