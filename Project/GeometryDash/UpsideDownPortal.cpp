#include "pch.h"
#include "UpsideDownPortal.h"
#include "Player.h"

UpsideDownPortal::UpsideDownPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: Portal(position, pPlayer, pTexture, rotation)
{
	GetParticleSystem().SetColor(Color4f{ 1.f, 1.f, 0.f, 1.f });
}

void UpsideDownPortal::ExecuteEffect()
{
	if (!m_pPlayer->IsGravityFlipped())
	{
		m_pPlayer->GetCurrentGameMode()->SetHavingEffect(true);
	}

	m_pPlayer->SetGravityFlipped(true);
}
