#pragma once
#include "JumpOrb.h"
#include "Vector2f.h"

class Texture;

class RedOrb final : public JumpOrb
{
public:
	explicit RedOrb(const Vector2f& position, Texture* texture, Level* pLevel);
	
private:
	const float m_TargetHeight{ 4.1f };
	Texture* m_pTexture;
};