#pragma once
#include "PlayerSpeedModifier.h"

class FastSpeedModifier final : public PlayerSpeedModifier
{
public:
	FastSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture);
	FastSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
};

