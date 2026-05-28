#pragma once
#include "Trigger.h"
#include "Tween.h"

class Player;

class FinishTrigger final : public Trigger
{
public:
	explicit FinishTrigger() = default;
	explicit FinishTrigger(float xPos, Player* pPlayer);

	FinishTrigger& operator=(const FinishTrigger& rhs) = delete;

	void Update(float deltaTime) override;

private:
	Player* m_pPlayer{};

	Vector2f m_Point0{};
	Vector2f m_Point1{};
	Vector2f m_Point2{};
	Vector2f m_Point3{};

	const float m_Duration{ 1.5f };

	Tween m_BezierTween{};

	void ExecuteEffect() override;
};