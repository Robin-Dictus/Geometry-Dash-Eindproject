#include "pch.h"
#include "MiniPortal.h"
#include "Player.h"

int MiniPortal::m_NUMINSTANCES{};

MiniPortal::MiniPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: Portal(position, pPlayer, pTexture, rotation)
{
	++m_NUMINSTANCES;
	GetParticleSystem().SetColor(Color4f{ 1.f, 0.f, 1.f, 1.f });
}

MiniPortal::~MiniPortal()
{
}

void MiniPortal::ExecuteEffect()
{
	m_pPlayer->SetMini(true);
}

MiniPortal& MiniPortal::operator=(MiniPortal& other)
{
	return other;
}