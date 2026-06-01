#include "pch.h"
#include "NormalGravityPortal.h"
#include "Player.h"

NormalGravityPortal::NormalGravityPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: Portal(position, pPlayer, pTexture, rotation)
{
	GetParticleSystem().SetColor(Color4f{ 0.f, 0.75f, 1.f, 1.f });
}

void NormalGravityPortal::ExecuteEffect()
{
	if (m_pPlayer->IsGravityFlipped())
	{
		m_pPlayer->GetCurrentGameMode()->SetHavingEffect(true);
	}

	m_pPlayer->SetGravityFlipped(false);
}