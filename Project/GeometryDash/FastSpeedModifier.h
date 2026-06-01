#pragma once
#include "PlayerSpeedModifier.h"

class FastSpeedModifier final : public PlayerSpeedModifier
{
public:
	explicit FastSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture);
	explicit FastSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
};

