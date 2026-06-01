#pragma once
#include "PlayerSpeedModifier.h"

class NormalSpeedModifier final : public PlayerSpeedModifier
{
public:
	explicit NormalSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture);
	explicit NormalSpeedModifier(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
};