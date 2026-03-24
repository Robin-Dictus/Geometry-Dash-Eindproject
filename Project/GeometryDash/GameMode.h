#pragma once
#include "Vector2f.h"

class Texture;

class Input;

class GameMode
{
public:
	GameMode();
	virtual ~GameMode();
	virtual void Update(float deltaTime, Input* pInput);
	virtual void Draw() const;

	virtual void HandleInput(Input* pInput, float deltaTime = 0.f);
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
	void SetGravityFlipped(bool flipped);
	void SetAngle(float angle);

	float GetTerminalVelocity() const;

protected:
	void SetGravityStrength(float strength);
	virtual void HandleGravity(float deltaTime);

	void SetRadius(float radius);
	float GetAngle() const;
	bool IsOnGround();

	Texture* GetTexture() const;

	SDL_Scancode GetJumpKey() const;

private:
	Vector2f m_Position{};
	Vector2f m_Velocity{};
	bool m_GravityIsFlipped{};
	bool m_IsOnGround{ };
	float m_GravityStrength{ 2000.f };
	float m_Radius{ 25.f };

	const float m_TerminalVelocity{ -800.0f };

	Texture* m_pTexture{};

	float m_FloorPosition{ 100.f };
	float m_CollisionYPosition{ 100.f };
	float m_CurrentAngle{ 0.f };

	static const SDL_Scancode m_JumpKey;

	void HandleCameraMovement(float deltaTime);
	virtual void HandleRotation(float deltaTime) = 0;
};