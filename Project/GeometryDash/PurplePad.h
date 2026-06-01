#pragma once
#include "Pad.h"

class PurplePad final : public Pad
{
public:
	explicit PurplePad(const Vector2f& position, Level* level, Texture* texture);
	explicit PurplePad(float x, float y, Level* level, Texture* texture);
	
private:
	const float m_TargetHeight{ 1.8f };
};