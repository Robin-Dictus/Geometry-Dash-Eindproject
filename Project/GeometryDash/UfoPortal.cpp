#include "pch.h"
#include "UfoPortal.h"

UfoPortal::UfoPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Ufo)
{
	GetParticleSystem().SetColor(Color4f{ 0.66f, 0.66f, 0.f, 1.f });
}