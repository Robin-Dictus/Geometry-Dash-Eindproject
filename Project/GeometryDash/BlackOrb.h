#pragma once
#include "Orb.h"

class Texture;

class BlackOrb : public Orb
{
public:
	BlackOrb(const Vector2f& position, Texture* sprite, Level* level);
	~BlackOrb();

	void ExecuteEffect() override;

private:
	static int m_NumInstances;
};