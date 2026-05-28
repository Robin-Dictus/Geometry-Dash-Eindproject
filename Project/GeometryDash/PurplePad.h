#pragma once
#include "Pad.h"

class PurplePad final : public Pad
{
public:
	PurplePad(const Vector2f& position, Level* level, Texture* texture);
	PurplePad(float x, float y, Level* level, Texture* texture);
	~PurplePad() override = default;

private:
	const float m_TargetHeight{ 1.8f };
};