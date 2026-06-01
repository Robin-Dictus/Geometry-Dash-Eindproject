#pragma once
#include "GameMode.h"
#include "Trail.h"

class Sprite;

class Robot final : public GameMode
{
public:
	explicit Robot(Input* pInput);
	explicit Robot(const Robot&) = delete;
	explicit Robot(Robot&&) = delete;

	Robot& operator=(const Robot&) = delete;
	Robot& operator=(Robot&&) = delete;

	~Robot();

	void Update(float deltaTime) override;
	void Draw() const override;

	void ExecuteBehaviour(float deltaTime = 0.f) override;

	void ResetJump();

	void Reset() override;
	void ClearTrail() override;
	void ResetTrail() override;

private:
	enum class State
	{
		Walking,
		Jumping,
		Falling
	};

	State m_CurrentState{ State::Walking };

	Trail m_Trail{ 50.f, Color4f{ 0.f, 1.f, 1.f, 1.f} };

	float m_JumpStrength{ 0.24f };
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