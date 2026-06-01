#pragma once
#include "Portal.h"

class NormalSizePortal final : public Portal
{
public:
	explicit NormalSizePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	
	void ExecuteEffect() override;
};