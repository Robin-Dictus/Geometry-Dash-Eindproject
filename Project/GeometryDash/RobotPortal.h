#pragma once
#include "GamemodePortal.h"

class RobotPortal final : public GamemodePortal
{
public:
	explicit RobotPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
};

