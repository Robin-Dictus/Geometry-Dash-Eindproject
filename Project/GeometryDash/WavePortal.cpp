#include "pch.h"
#include "WavePortal.h"

int WavePortal::m_NUMINSTANCES{};

WavePortal::WavePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Wave)
{
	++m_NUMINSTANCES;
	GetParticleSystem().SetColor(Color4f{ 0.f, 1.f, 1.f, 1.f });
}

WavePortal::~WavePortal()
{
}

WavePortal& WavePortal::operator=(WavePortal& other)
{
	return other;
}