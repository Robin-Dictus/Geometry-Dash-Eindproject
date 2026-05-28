#include "pch.h"
#include "NormalSizePortal.h"
#include "Player.h"

int NormalSizePortal::m_NUMINSTANCES{};

NormalSizePortal::NormalSizePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: Portal(position, pPlayer, pTexture, rotation)
{
	++m_NUMINSTANCES;
	GetParticleSystem().SetColor(Color4f{ 0.f, 1.f, 0.f, 1.f });
}

NormalSizePortal::~NormalSizePortal()
{
}

void NormalSizePortal::ExecuteEffect()
{
	m_pPlayer->SetMini(false);
}

NormalSizePortal& NormalSizePortal::operator=(NormalSizePortal& other)
{
	return other;
}