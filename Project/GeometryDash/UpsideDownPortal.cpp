#include "pch.h"
#include "UpsideDownPortal.h"
#include "Player.h"

int UpsideDownPortal::m_NUMINSTANCES{};

UpsideDownPortal::UpsideDownPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: Portal(position, pPlayer, pTexture, rotation)
{
	++m_NUMINSTANCES;
	GetParticleSystem().SetColor(Color4f{ 1.f, 1.f, 0.f, 1.f });
}

UpsideDownPortal::~UpsideDownPortal()
{
}

void UpsideDownPortal::ExecuteEffect()
{
	if (!m_pPlayer->IsGravityFlipped())
	{
		m_pPlayer->GetCurrentGameMode()->SetHavingEffect(true);
	}

	m_pPlayer->SetGravityFlipped(true);
}
