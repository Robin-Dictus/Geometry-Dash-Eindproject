#pragma once
#include "GamemodePortal.h"

class CubePortal final : public GamemodePortal
{
public:
	explicit CubePortal() = delete;
	explicit CubePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	explicit CubePortal(const CubePortal&) = default;
	explicit CubePortal(CubePortal&&) = default;

	CubePortal& operator=(const CubePortal& other) = delete;
	CubePortal& operator=(CubePortal&&) = delete;

	~CubePortal() = default;
};

