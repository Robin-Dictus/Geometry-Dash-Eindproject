#include "pch.h"
#include "NormalSizePortal.h"
#include "Player.h"

NormalSizePortal::NormalSizePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: Portal(position, pPlayer, pTexture, rotation)
{
	GetParticleSystem().SetColor(Color4f{ 0.f, 1.f, 0.f, 1.f });
}

void NormalSizePortal::ExecuteEffect()
{
	m_pPlayer->SetMini(false);
}