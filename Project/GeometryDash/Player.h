#pragma once
#include "Vector2f.h"
#include "Input.h"
#include "GameMode.h"
#include "Cube.h"
#include "Ship.h"
#include "Robot.h"
#include "Wave.h"

class Texture;

class Player
{
public:
	enum class SpeedState
	{
		Half,
		Normal,
		Double
	};

	enum class Mode
	{
		Cube,
		Ship,
		Robot,
		Wave
	};
	
	Player(const Vector2f& position);
	Player(float x, float y);
	~Player();

	bool IsColliding(Rectf* rect) const;
	bool PressedJumpKey() const;
	bool IsHoldingJumpKey() const;
	bool ReleasedJumpKeyMidAir() const;
	Circlef GetShape() const;
	float GetSpeed() const;
	Input* GetInput();
	float GetTerminalVelocity() const;
	bool IsGravityFlipped() const;
	Mode GetCurrentMode() const;

	// setters
	void SetPosition(const Vector2f& position);
	void SetGrounded(bool grounded);
	void SetCollisionPosition(float collisionPosition);
	void SetGravityFlipped(bool flipped);
	void SetAngle(float angle);
	void ResetJumpKeyPressed();

	void ChangeMode(Mode mode);

	// physics
	void SetVelocity(const Vector2f& velocity);
	void SetVelocity(float x, float y);

	void AddForce(const Vector2f& dir, float deltaTime);
	void AddForce(float x, float y, float deltaTime);

	void AddForceImpulse(const Vector2f& dir);
	void AddForceImpulse(float x, float y);
	// end physics

	void Jump(float jumpPower);

	void Draw() const;
	void Update(float deltaTime);

private:
	Mode m_Mode{ Mode::Robot };

	Vector2f m_Position{};
	Vector2f m_Velocity{};

	Vector2f m_LastModePosition{};
	Vector2f m_LastModeVelocity{};

	std::vector<GameMode*> m_Modes{};

	Cube* m_pCubeMode{};
	Ship* m_pShipMode{};
	Robot* m_pRobotMode{};
	Wave* m_pWaveMode{};

	const float m_FloorPosition{ 100.f };
	float m_CollisionPosition{ 100.f };

	SpeedState m_SpeedState{ SpeedState::Normal };
	const float m_DefaultSpeed{ 520.f };

	const float m_SpeedValues[3]
	{
		m_DefaultSpeed / 2,
		m_DefaultSpeed,
		m_DefaultSpeed * 2
	};

	float m_Speed{ 520.f };
	
	bool m_ReleasedJumpMidAir{};

	int m_Direction{ 1 };
	
	Texture* m_pCubeTexture{};
	Texture* m_pShipTexture{};
	Texture* m_pWaveTexture{};

	Input* m_pInput{};

	const SDL_Scancode m_JumpKey{ SDL_SCANCODE_SPACE };

	void DrawGameMode() const;

	void HandleGameModeState(float deltaTime);
	void HandleMovementState();

	GameMode* GetCurrentGameMode() const;
	int GetIndexFrom(Mode mode) const;
};