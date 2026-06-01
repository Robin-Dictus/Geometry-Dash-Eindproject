#pragma once
#include "JumpOrb.h"

class Texture;

class YellowOrb final : public JumpOrb
{
public:
	explicit YellowOrb(const Vector2f& position, Texture* texture, Level* pLevel);
	
private:
	const float m_TargetHeight{ 2.f };
};