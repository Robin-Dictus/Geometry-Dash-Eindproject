#include "pch.h"
#include "SlowSpeedModifier.h"

SlowSpeedModifier::SlowSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture)
	: PlayerSpeedModifier(position, pPlayer, Player::SpeedState::Half, pTexture)
{
}

SlowSpeedModifier::SlowSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: PlayerSpeedModifier(position, pPlayer, Player::SpeedState::Half, pTexture, rotation)
{
}