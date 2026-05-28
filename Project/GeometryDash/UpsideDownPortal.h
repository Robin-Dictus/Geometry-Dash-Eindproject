#pragma once
#include "Portal.h"

class UpsideDownPortal : public Portal
{
public:
	UpsideDownPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	~UpsideDownPortal();

	void ExecuteEffect() override;

private:
	static int m_NUMINSTANCES;
};

