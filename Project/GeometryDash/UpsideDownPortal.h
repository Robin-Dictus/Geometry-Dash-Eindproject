#pragma once
#include "Portal.h"

class UpsideDownPortal final : public Portal
{
public:
	explicit UpsideDownPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	
	void ExecuteEffect() override;
};