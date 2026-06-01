#include "pch.h"
#include "WavePortal.h"

WavePortal::WavePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Wave)
{
	GetParticleSystem().SetColor(Color4f{ 0.f, 1.f, 1.f, 1.f });
}