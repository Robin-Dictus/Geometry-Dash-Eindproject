#pragma once
#include "PlayerSpeedModifier.h"

class SlowSpeedModifier final : public PlayerSpeedModifier
{
public:
	explicit SlowSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture);
	explicit SlowSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
};