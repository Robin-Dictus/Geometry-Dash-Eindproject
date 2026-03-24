#include "pch.h"
#include "PurpleOrb.h"
#include "Level.h"
#include "Texture.h"
#include <iostream>

int PurpleOrb::m_NumInstances{};

PurpleOrb::PurpleOrb(const Vector2f& position, Texture* texture)
	: PurpleOrb::JumpOrb(position, 247.5f)
{
	m_pTexture = texture;
	++m_NumInstances;
}

PurpleOrb::~PurpleOrb()
{
	--m_NumInstances;

	if (m_NumInstances == 0)
	{
		delete m_pTexture;
	}
}