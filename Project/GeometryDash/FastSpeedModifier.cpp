#include "pch.h"
#include "FastSpeedModifier.h"

FastSpeedModifier::FastSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture)
	: PlayerSpeedModifier(position, pPlayer, Player::SpeedState::Double, pTexture)
{
}

FastSpeedModifier::FastSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: PlayerSpeedModifier(position, pPlayer, Player::SpeedState::Double, pTexture, rotation)
{
}