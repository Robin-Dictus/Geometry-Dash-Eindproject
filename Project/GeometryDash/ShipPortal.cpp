#include "pch.h"
#include "ShipPortal.h"

int ShipPortal::m_NUMINSTANCES{};

ShipPortal::ShipPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Ship)
{
	++m_NUMINSTANCES;
	GetParticleSystem().SetColor(Color4f{ 1.f, 0.f, 1.f, 1.f });
}

ShipPortal::~ShipPortal()
{
}

ShipPortal& ShipPortal::operator=(ShipPortal& other)
{
	return other;
}