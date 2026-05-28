#pragma once
#include "Portal.h"
class NormalSizePortal : public Portal
{
public:
	NormalSizePortal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	~NormalSizePortal();

	NormalSizePortal& operator=(NormalSizePortal& other);

	void ExecuteEffect() override;

private:
	static int m_NUMINSTANCES;
};