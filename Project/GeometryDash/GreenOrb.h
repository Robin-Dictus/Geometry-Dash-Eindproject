#pragma once
#include "JumpOrb.h"
#include "Vector2f.h"

class Player;
class Texture;
class Sprite;
class Level;

class GreenOrb : public JumpOrb
{
public:
	GreenOrb(const Vector2f& position, Texture* texture, Level* level);
	~GreenOrb();

	void ExecuteEffect() override;

private:
	Texture* m_pTexture;
	const float m_TargetHeight{ 2.1f };
	static int m_NumInstances;
};