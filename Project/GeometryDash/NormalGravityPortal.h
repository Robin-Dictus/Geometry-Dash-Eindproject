#pragma once
#include "Portal.h"

class NormalGravityPortal : public Portal
{
public:
	NormalGravityPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	~NormalGravityPortal();

	void ExecuteEffect() override;

private:
	static int m_NUMINSTANCES;
};