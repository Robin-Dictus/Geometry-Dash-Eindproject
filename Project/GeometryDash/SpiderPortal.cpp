#include "pch.h"
#include "SpiderPortal.h"
#include "Player.h"
#include "Texture.h"

int SpiderPortal::m_NUMINSTANCES{};

SpiderPortal::SpiderPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Spider)
{
	++m_NUMINSTANCES;
	GetParticleSystem().SetColor(Color4f{ 0.75f, 0.f, 0.75f, 1.f });
}

SpiderPortal::~SpiderPortal()
{
}

SpiderPortal& SpiderPortal::operator=(SpiderPortal& other)
{
	return other;
}