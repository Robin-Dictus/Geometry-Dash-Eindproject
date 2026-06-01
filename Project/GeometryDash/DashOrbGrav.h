#pragma once
#include "DashOrb.h"

class Sprite;

class DashOrbGrav final : public DashOrb
{
public:
	explicit DashOrbGrav(const Vector2f& position, Texture* texture, Level* pLevel, Sprite* animation);
	
	void Update(float deltaTime = 0.f) override;
};