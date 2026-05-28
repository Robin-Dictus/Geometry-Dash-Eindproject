#pragma once
#include "JumpOrb.h"

class Texture;

class PurpleOrb : public JumpOrb
{
public:
	PurpleOrb(const Vector2f& position, Texture* texture, Level* pLevel);
	~PurpleOrb();

private:
	Texture* m_pTexture;
	const float m_TargetHeight{ 1.1f };

	static int m_NumInstances;
};