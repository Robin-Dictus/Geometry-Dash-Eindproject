#pragma once
#include "JumpOrb.h"

class Texture;

class YellowOrb : public JumpOrb
{
public:
	YellowOrb(const Vector2f& position, Texture* texture);
	~YellowOrb();

private:
	static Texture* m_pTexture;
	static int m_NumInstances;
};