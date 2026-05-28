#include "pch.h"
#include "RedPad.h"

RedPad::RedPad(const Vector2f& position, Level* level, Texture* texture)
	: Pad::Pad(position, level, texture)
{
	SetTargetHeight(m_TargetHeight, 4.1f, 7.7f);
}

RedPad::RedPad(float x, float y, Level* level, Texture* texture)
	: RedPad(Vector2f{ x, y }, level, texture)
{
}