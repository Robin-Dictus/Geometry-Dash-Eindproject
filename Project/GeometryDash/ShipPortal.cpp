#include "pch.h"
#include "ShipPortal.h"

ShipPortal::ShipPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Ship)
{
	GetParticleSystem().SetColor(Color4f{ 1.f, 0.f, 1.f, 1.f });
}