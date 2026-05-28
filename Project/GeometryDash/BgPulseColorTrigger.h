#pragma once
#include "Trigger.h"
#include "HSV4f.h"
#include "Tween.h"

class Player;
class Background;

class BgPulseColorTrigger final : public Trigger
{
public:
	enum class State
	{
		fadingIn,
		holding,
		fadingOut,
		disabled
	};

	explicit BgPulseColorTrigger(float xPos, Player* pPlayer, Background* pBackground, float fadeInTime, float holdTime, float fadeOutTime, const HSV4f& pulseHsv, bool addsHsv = false);
	explicit BgPulseColorTrigger(float xPos, Player* pPlayer, Background* pBackground, float fadeInTime, float holdTime, float fadeOutTime, const Color4f& pulseColor, bool addsHsv = false);

	virtual void Update(float deltaTime) override;
	
	void Reset() override;

private:
	Color4f m_OriginalColor{};
	Color4f m_Color{};
	HSV4f m_PulseHsv{};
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

	Background* m_pBackground;

	virtual void ExecuteEffect() override;

	void HandlePulsingState(float deltaTime);
};