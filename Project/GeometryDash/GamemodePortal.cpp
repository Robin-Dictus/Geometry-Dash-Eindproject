#include "pch.h"
#include "GamemodePortal.h"

GamemodePortal::GamemodePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation, Player::Mode mode)
	: Portal(position, pPlayer, pTexture, rotation)
{
	m_Mode = mode;
}

void GamemodePortal::ExecuteEffect()
{
	m_pPlayer->ChangeMode(m_Mode);
}