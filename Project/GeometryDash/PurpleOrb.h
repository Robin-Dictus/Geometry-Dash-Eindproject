#pragma once
#include "JumpOrb.h"

class Texture;

class PurpleOrb final : public JumpOrb
{
public:
	explicit PurpleOrb(const Vector2f& position, Texture* texture, Level* pLevel);
	
private:
	Texture* m_pTexture;
	const float m_TargetHeight{ 1.1f };
};