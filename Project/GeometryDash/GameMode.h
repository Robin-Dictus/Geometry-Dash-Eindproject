#pragma once
#include "Vector2f.h"
#include "Trail.h"

class Texture;

class Input;

class GameMode
{
public:
	explicit GameMode(Input* pInput);
	explicit GameMode(const GameMode&) = default;
	explicit GameMode(GameMode&&) = delete;

	GameMode& operator=(const GameMode&) = default;
	GameMode& operator=(GameMode&&) = delete;

	virtual ~GameMode();

	virtual void Update(float deltaTime);
	virtual void Draw() const;

	virtual void HandleInput(float deltaTime = 0.f);
	virtual void ExecuteBehaviour(float deltaTime = 0.f) = 0;

	bool IsGravityFlipped() const;
	Vector2f GetVelocity() const;
	float GetRadius() const;

	void SetGrounded(bool grounded);
	void SetVelocity(const Vector2f& velocity);
	void SetVelocity(float x, float y);

	void SetPosition(const Vector2f& position);
	Vector2f GetPosition() const;
	void SetTexture(Texture* texture);

	void SetCollisionPosition(float collisionPosition);
	virtual void SetGravityFlipped(bool flipped);
	void SetAngle(float angle);
	virtual void SetMini(bool mini);
	void SetHavingEffect(bool experiencingEffect);

	float GetFloorPosition() const;
	float GetTerminalVelocity() const;
	bool IsHavingEffect() const;

	int GetGravityScale() const;

	void BlockJumpOnHold();
	bool IsOnGround() const;

	virtual void Reset();
	virtual void ClearTrail();
	virtual void ResetTrail();

	Trail& GetTrail();
	static float GetGravityStrength();

protected:
	void SetGravityStrength(float strength);
	virtual void HandleGravity(float deltaTime);

	bool IsHoldingJumpKey() const;
	bool PressedJumpKey() const;
	bool ReleasedJumpKey() const;

	void SetRadius(float radius);
	float GetAngle() const;

	bool IsMini() const;

	Texture* GetTexture() const;

	SDL_Scancode GetJumpKey() const;

	void DrawTrail() const;

private:
	Vector2f m_Position{};
	Vector2f m_Velocity{};

	Trail m_EffectTrail{ 10.f, Color4f{ 0.f, 1.f, 1.f, 1.f } };

	bool m_GravityIsFlipped{};
	bool m_IsOnGround{};
	bool m_IsMini{};

	float m_GravityStrength{ 4000.f };
	float m_Radius{ 25.f };
	float m_DefaultRadius{ 25.f };
	float m_MiniRadius{};

	static float m_GRAVITYSTRENGTH;

	Input* m_pInput;

	float m_TerminalVelocity{ -1000.0f };

	Texture* m_pTexture{};

	float m_FloorPosition{ 100.f };
	float m_CollisionYPosition{ 100.f };
	float m_CurrentAngle{ 0.f };
	bool m_CanJumpOnHold{ true };

	bool m_IsHavingEffect{};

	static const SDL_Scancode m_JumpKey;

	virtual void HandleRotation(float deltaTime) = 0;
};