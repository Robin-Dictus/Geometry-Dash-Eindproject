#include "pch.h"
#include "NormalSpeedModifier.h"

NormalSpeedModifier::NormalSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture)
	: PlayerSpeedModifier(position, pPlayer, Player::SpeedState::Normal, pTexture)
{
}

NormalSpeedModifier::NormalSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: PlayerSpeedModifier(position, pPlayer, Player::SpeedState::Normal, pTexture, rotation)
{
}