#pragma once
#include "PlayerSpeedModifier.h"

class SlowSpeedModifier final : public PlayerSpeedModifier
{
public:
	SlowSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture);
	SlowSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
};
