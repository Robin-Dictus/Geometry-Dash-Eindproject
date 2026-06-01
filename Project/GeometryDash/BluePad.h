#pragma once
#include "Pad.h"
#include "Vector2f.h"

class BluePad final : public Pad
{
public:
	explicit BluePad(const Vector2f& position, Level* level, Texture* texture);
	explicit BluePad(float x, float y, Level* level, Texture* texture);
	
	void ExecuteEffect() override;

private:
	const float m_TargetHeight{ 2.f };
};