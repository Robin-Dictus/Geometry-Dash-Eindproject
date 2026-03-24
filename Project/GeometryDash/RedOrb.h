#pragma once
#include "JumpOrb.h"
#include "Vector2f.h"

class Texture;

class RedOrb : public JumpOrb
{
public:
	RedOrb(const Vector2f& position, Texture* texture);
	~RedOrb();

private:
	Texture* m_pTexture;

	static int m_NumInstances;
};