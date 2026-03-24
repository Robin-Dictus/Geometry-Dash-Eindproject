#include "pch.h"
#include "YellowPad.h"

int YellowPad::m_NumInstances{};
Texture* YellowPad::m_pTexture{};

YellowPad::YellowPad(const Vector2f& position, Level* level, Texture* texture)
	:
	Pad::Pad(position, level, texture)
{
	++m_NumInstances;
	if (m_pTexture == nullptr)
	{
		m_pTexture = texture;
	}
}

YellowPad::YellowPad(float x, float y, Level* level, Texture* texture)
	:
	YellowPad(Vector2f{ x, y }, level, texture)
{
}

YellowPad::~YellowPad()
{
	--m_NumInstances;

	if (m_NumInstances == 0)
	{
		delete m_pTexture;
	}
}

void YellowPad::ExecuteEffect()
{
	Player* player{ GetLevel()->GetPlayer() };

	player->Jump(m_JumpPower);
}