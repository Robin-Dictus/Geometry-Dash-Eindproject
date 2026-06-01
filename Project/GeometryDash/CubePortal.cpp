#include "pch.h"
#include "CubePortal.h"

CubePortal::CubePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Cube)
{
}