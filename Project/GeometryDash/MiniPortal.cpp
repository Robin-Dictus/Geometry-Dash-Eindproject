#include "pch.h"
#include "MiniPortal.h"
#include "Player.h"

MiniPortal::MiniPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: Portal(position, pPlayer, pTexture, rotation)
{
	GetParticleSystem().SetColor(Color4f{ 1.f, 0.f, 1.f, 1.f });
}

void MiniPortal::ExecuteEffect()
{
	m_pPlayer->SetMini(true);
}