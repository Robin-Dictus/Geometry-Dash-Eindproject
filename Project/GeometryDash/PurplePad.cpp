#include "pch.h"
#include "PurplePad.h"

PurplePad::PurplePad(const Vector2f& position, Level* level, Texture* texture)
	: Pad::Pad(position, level, texture)
{
	SetTargetHeight(m_TargetHeight, 1.3f, 2.1f);
}

PurplePad::PurplePad(float x, float y, Level* level, Texture* texture)
	: PurplePad(Vector2f{ x, y }, level, texture)
{
}