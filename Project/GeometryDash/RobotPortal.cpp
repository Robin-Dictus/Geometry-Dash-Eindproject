#include "pch.h"
#include "RobotPortal.h"

RobotPortal::RobotPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Robot)
{
	GetParticleSystem().SetColor(Color4f{ 0.5f, 0.5f, 0.5f, 1.f });
}