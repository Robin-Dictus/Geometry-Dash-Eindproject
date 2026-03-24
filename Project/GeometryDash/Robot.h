#pragma once
#include "GameMode.h"
#include "Trail.h"

class Sprite;

class Robot final : public GameMode
{
public:
	Robot();
	~Robot();

	void Update(float deltaTime, Input* pInput) override;
	void Draw() const override;

	void ExecuteBehaviour(float deltaTime = 0.f) override;

	void ResetJump();
private:
	enum class State
	{
		Walking,
		Jumping,
		Falling
	};

	State m_CurrentState{ State::Walking };

	Trail m_Trail{ 7.5f, Color4f{ 1.f, 1.f, 0.f, 1.f} };

	const float m_JumpStrength{ 240.f };
	const float m_MaxTimeHolding{ 0.288f };

	float m_JumpTimer{};
	bool m_IsJumping{};

	Sprite* m_pWalkingSprite{};
	Sprite* m_pJumpingSprite{};
	Sprite* m_pFallingSprite{};

	Vector2f m_PositionReference{};

	void Jump();
	void HandleRotation(float deltaTime) override;
	void HandleCurrentState(float deltaTime);
};