#pragma once
#include "Portal.h"

class NormalGravityPortal final : public Portal
{
public:
	explicit NormalGravityPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	
	void ExecuteEffect() override;
};