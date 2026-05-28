#pragma once
#include "PlayerSpeedModifier.h"

class NormalSpeedModifier final : public PlayerSpeedModifier
{
public:
	NormalSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture);
	NormalSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
};