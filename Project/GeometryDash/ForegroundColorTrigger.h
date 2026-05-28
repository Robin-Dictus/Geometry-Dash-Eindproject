#pragma once
#include "Trigger.h"

class ForegroundColor;

class ForegroundColorTrigger final : public Trigger
{
public:
	explicit ForegroundColorTrigger(float xPosition, Player* pPlayer, float duration, const Color4f& targetColor, ForegroundColor* foreground);

private:
	float m_Duration{};
	Color4f m_TargetColor{};
	ForegroundColor* m_pForegroundColor{};

	void ExecuteEffect() override;
};

