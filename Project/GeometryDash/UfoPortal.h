#pragma once
#include "GamemodePortal.h"

class UfoPortal final : public GamemodePortal
{
public:
	explicit UfoPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	~UfoPortal();

	UfoPortal& operator=(UfoPortal& other);

private:
	static int m_NUMINSTANCES;
};