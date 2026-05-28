#include "pch.h"
#include "RobotPortal.h"

int RobotPortal::m_NUMINSTANCES{};

RobotPortal::RobotPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Robot)
{
	++m_NUMINSTANCES;
	GetParticleSystem().SetColor(Color4f{ 0.5f, 0.5f, 0.5f, 1.f });
}

RobotPortal::~RobotPortal()
{
}

RobotPortal& RobotPortal::operator=(RobotPortal& other)
{
	return other;
}