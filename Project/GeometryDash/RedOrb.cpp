#include "pch.h"
#include "RedOrb.h"
#include "Level.h"
#include "Texture.h"
#include <iostream>

int RedOrb::m_NumInstances{};

RedOrb::RedOrb(const Vector2f& position, Texture* texture)
	:
	RedOrb::JumpOrb(position, 922.5f)
{
	++m_NumInstances;
	
	m_pTexture = texture;
}

RedOrb::~RedOrb()
{
	--m_NumInstances;

	if (m_NumInstances == 0)
	{
		delete m_pTexture;
	}
}