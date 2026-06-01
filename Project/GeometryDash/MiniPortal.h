#pragma once
#include "Portal.h"

class MiniPortal final : public Portal
{
public:
	explicit MiniPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	
	void ExecuteEffect() override;
};