#include "pch.h"
#include "YellowPad.h"
#include <iostream>

YellowPad::YellowPad(const Vector2f& position, Level* level, Texture* texture)
	: Pad::Pad(position, level, texture)
{
	SetTargetHeight(m_TargetHeight, 2.4f, 4.9f);
}

YellowPad::YellowPad(float x, float y, Level* level, Texture* texture)
	: YellowPad(Vector2f{ x, y }, level, texture)
{
	SetTargetHeight(m_TargetHeight, 2.4f, 4.9f);
}