#pragma once
#include "JumpOrb.h"
#include "Vector2f.h"

class Player;
class Texture;
class Sprite;

class BlueOrb : public JumpOrb
{
public:
	BlueOrb(const Vector2f& position, Texture* texture, Level* level);
	~BlueOrb();

	void ExecuteEffect() override;

private:
	Player* m_pPlayer{};
	static Texture* m_pTexture;

	static int m_NumInstances;
};

