#pragma once
#include "GameMode.h"
#include "utils.h"
#include "Trail.h"

class Level;
class Input;
class Sprite;

class Spider final : public GameMode
{
public:
	explicit Spider() = default;
	explicit Spider(Level* pLevel, Input* pInput);
	explicit Spider(const Spider&) = delete;
	explicit Spider(Spider&&) = delete;

	Spider& operator=(const Spider&) = delete;
	Spider& operator=(Spider&&) = delete;

	~Spider();

	void HandleInput(float deltaTime) override;
	void Draw() const override;

	void HandleCurrentState(float deltaTime);
	void Update(float deltaTime) override;

	void Reset() override;
	void ClearTrail() override;
	void ResetTrail() override;

private:
	enum class State
	{
		Walking,
		Falling
	};

	State m_CurrentState{};

	Trail m_Trail{ 15.f, Color4f{ 0.f, 1.f, 1.f, 1.f} };

	const float m_Scale{ 0.7f };

	Vector2f m_DrawOffset{ -30.f / m_Scale, -15.f / m_Scale };

	Sprite* m_pWalkingSprite{};
	Sprite* m_pFallingSprite{};

	utils::HitInfo hit{};
	Level* m_pLevel{};

	const float m_RayDistance{ 400.f };

	bool m_ReleasedJumpMidair{};

	void ExecuteBehaviour(float deltaTime) override;

	bool HitAnyPlatform(Level* pLevel);
	bool HitAnyObstacle(Level* pLevel);

	void DrawCorrectAnimation() const;

	void HandleRotation(float deltaTime) override;
};