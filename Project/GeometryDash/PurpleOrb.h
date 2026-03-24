#pragma once
#include "JumpOrb.h"

class Texture;

class PurpleOrb : public JumpOrb
{
public:
	PurpleOrb(const Vector2f& position, Texture* texture);
	~PurpleOrb();

private:
	Texture* m_pTexture;

	static int m_NumInstances;
};