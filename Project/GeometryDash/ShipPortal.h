#pragma once
#include "GamemodePortal.h"

class ShipPortal final : public GamemodePortal
{
public:
	explicit ShipPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
};