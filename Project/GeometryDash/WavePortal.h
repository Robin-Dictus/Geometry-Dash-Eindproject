#pragma once
#include "GamemodePortal.h"

class WavePortal final : public GamemodePortal
{
public:
	explicit WavePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
};