#pragma once
#include "Pad.h"

class YellowPad final : public Pad
{
public:
	YellowPad(const Vector2f& position, Level* level, Texture* texture);
	YellowPad(float x, float y, Level* level, Texture* texture);
	~YellowPad() override = default;

private:
	const float m_TargetHeight{ 4.4f };
};