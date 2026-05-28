#pragma once
#include "GamemodePortal.h"

class SpiderPortal : public GamemodePortal
{
public:
	explicit SpiderPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	~SpiderPortal();

	SpiderPortal& operator=(SpiderPortal& other);

private:
	static int m_NUMINSTANCES;
};