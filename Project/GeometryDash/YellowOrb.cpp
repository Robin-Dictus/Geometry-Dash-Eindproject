#include "pch.h"
#include "YellowOrb.h"
#include "Level.h"
#include "Texture.h"
#include <iostream>

int YellowOrb::m_NumInstances{};
Texture* YellowOrb::m_pTexture{};

YellowOrb::YellowOrb(const Vector2f& position, Texture* texture)
	:
	YellowOrb::JumpOrb(position, 472.5f)
{
	++m_NumInstances;
}

YellowOrb::~YellowOrb()
{
	--m_NumInstances;

	if (m_NumInstances == 0)
	{
		delete m_pTexture;
	}
}