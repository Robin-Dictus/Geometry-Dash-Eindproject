#pragma once
#include "Trigger.h"
#include "Tween.h"
#include "HSV3f.h"

class ForegroundColor;

class FgPulseColorTrigger final : public Trigger
{
public:
	enum class State
	{
		fadingIn,
		holding,
		fadingOut,
		disabled
	};

	explicit FgPulseColorTrigger(float xPos, Player* pPlayer, ForegroundColor* pForeground, float fadeInTime, float holdTime, float fadeOutTime, const HSV3f& pulseHsv, bool addsHsv = false);
	explicit FgPulseColorTrigger(float xPos, Player* pPlayer, ForegroundColor* pForeground, float fadeInTime, float holdTime, float fadeOutTime, const Color4f& pulseColor, bool addsHsv = false);
	
	virtual void Update(float deltaTime) override;

	void Reset() override;

private:
	Color4f m_OriginalColor{};
	Color4f m_Color{};
	HSV3f m_PulseHsv{};
	Color4f m_PulseColor{};

	State m_State{ State::disabled };

	float m_FadeInTime{};
	float m_HoldTime{};
	float m_FadeOutTime{};

	float m_HoldTimer{};
	bool m_HasToHold{};

	Tween m_FadeInTween{};

	Tween m_FadeOutTween{};

	bool m_AddsHsv{};

	bool m_HasTriggered{};

	ForegroundColor* m_pForeground;

	virtual void ExecuteEffect() override;

	void HandlePulsingState(float deltaTime);
};