#pragma once
#include "JumpOrb.h"

class Texture;

class YellowOrb : public JumpOrb
{
public:
	YellowOrb(const Vector2f& position, Texture* texture, Level* pLevel);
	~YellowOrb();

private:
	const float m_TargetHeight{ 2.f };
};