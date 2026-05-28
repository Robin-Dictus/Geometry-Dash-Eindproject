#pragma once
#include "Portal.h"

class MiniPortal final : public Portal
{
public:
	MiniPortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	~MiniPortal();

	MiniPortal& operator=(MiniPortal& other);

	void ExecuteEffect() override;

private:
	static int m_NUMINSTANCES;
};