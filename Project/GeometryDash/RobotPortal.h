#pragma once
#include "GamemodePortal.h"

class RobotPortal final : public GamemodePortal
{
public:
	explicit RobotPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	~RobotPortal();

	RobotPortal& operator=(RobotPortal& other);

private:
	static int m_NUMINSTANCES;
};

