#include "pch.h"
#include "CubePortal.h"

int CubePortal::m_NUMINSTANCES{};

CubePortal::CubePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: GamemodePortal(position, pPlayer, pTexture, rotation, Player::Mode::Cube)
{
	++m_NUMINSTANCES;
}

CubePortal::~CubePortal()
{
}

CubePortal& CubePortal::operator=(CubePortal& other)
{
	return other;
}