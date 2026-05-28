#pragma once
#include "Pad.h"


class RedPad final : public Pad
{
public:
	RedPad(const Vector2f& position, Level* level, Texture* texture);
	RedPad(float x, float y, Level* level, Texture* texture);
	~RedPad() override = default;

private:
	const float m_TargetHeight{ 6.9f };
};