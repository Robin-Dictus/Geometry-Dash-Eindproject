#pragma once
#include "GamemodePortal.h"

class CubePortal final : public GamemodePortal
{
public:
	explicit CubePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	~CubePortal();

	CubePortal& operator=(CubePortal& other);

private:
	static int m_NUMINSTANCES;
};

