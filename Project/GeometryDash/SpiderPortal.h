#pragma once
#include "GamemodePortal.h"

class SpiderPortal final : public GamemodePortal
{
public:
	explicit SpiderPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
};