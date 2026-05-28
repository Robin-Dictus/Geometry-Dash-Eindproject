#pragma once
#include "JumpOrb.h"
#include "Vector2f.h"

class Texture;

class RedOrb : public JumpOrb
{
public:
	RedOrb(const Vector2f& position, Texture* texture, Level* pLevel);
	~RedOrb();

private:
	const float m_TargetHeight{ 4.1f };
	Texture* m_pTexture;

	static int m_NumInstances;
};