#pragma once
#include "Pad.h"

class YellowPad : public Pad
{
public:
	YellowPad(const Vector2f& position, Level* level, Texture* texture);
	YellowPad(float x, float y, Level* level, Texture* texture);
	~YellowPad();

private:
	static Texture* m_pTexture;
	static int m_NumInstances;
	const float m_JumpPower{ 1200.f };

	void ExecuteEffect() override;
};