#pragma once
#include "Portal.h"
#include "Player.h"
#include "Texture.h"

class GamemodePortal : public Portal
{
public:
	explicit GamemodePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation, Player::Mode mode);

	void ExecuteEffect() override;

private:
	Player::Mode m_Mode{};
};