#pragma once
#include "Trigger.h"

class Background;

class BackgroundColorTrigger final : public Trigger
{
public:
	explicit BackgroundColorTrigger(float xPosition, Player* pPlayer, Background* pBackground, float duration, const Color4f& targetColor);

private:
	Background* m_pBackground{};
	float m_Duration{};
	Color4f m_TargetColor{};

	void ExecuteEffect() override;
};