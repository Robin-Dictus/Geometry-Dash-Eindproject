#pragma once
#include "Pad.h"

class RedPad final : public Pad
{
public:
	explicit RedPad(const Vector2f& position, Level* level, Texture* texture);
	explicit RedPad(float x, float y, Level* level, Texture* texture);
	
private:
	const float m_TargetHeight{ 6.9f };
};