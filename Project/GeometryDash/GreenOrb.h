#pragma once
#include "JumpOrb.h"
#include "Vector2f.h"

class Player;
class Texture;
class Sprite;
class Level;

class GreenOrb final : public JumpOrb
{
public:
	explicit GreenOrb(const Vector2f& position, Texture* texture, Level* level);
	
	void ExecuteEffect() override;

private:
	Texture* m_pTexture;
	const float m_TargetHeight{ 2.1f };
};