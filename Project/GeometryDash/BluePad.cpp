#include "pch.h"
#include "BluePad.h"
#include "Level.h"
#include "Player.h"
#include "Texture.h"
#include "Vector2f.h"

BluePad::BluePad(const Vector2f& position, Level* level, Texture* texture)
	: Pad::Pad(position, level, texture)
{
	SetTargetHeight(m_TargetHeight, m_TargetHeight, m_TargetHeight);
}

BluePad::BluePad(float x, float y, Level* level, Texture* texture)
	: BluePad(Vector2f{ x, y }, level, texture)
{
}

void BluePad::ExecuteEffect()
{
	Player* player{ GetLevel()->GetPlayer() };

	if (!player->IsHavingOrbEffect())
	{
		player->SetGrounded(false);
		player->SetGravityFlipped(!player->IsGravityFlipped());
		player->Jump(-GetJumpPower());

		player->SetHavingOrbEffect(true);
	}
}