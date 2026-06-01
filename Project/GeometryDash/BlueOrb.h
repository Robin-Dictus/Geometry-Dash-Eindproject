#pragma once
#include "JumpOrb.h"
#include "Vector2f.h"

class Player;
class Texture;
class Sprite;

class BlueOrb final: public JumpOrb
{
public:
	explicit BlueOrb(const Vector2f& position, Texture* texture, Level* level);
	
	void ExecuteEffect() override;

private:
	Player* m_pPlayer{};
	static Texture* m_pTexture;
	const float m_TargetHeight{ 0.5f };

	static int m_NumInstances;
};

