#pragma once
#include "Vector2f.h"
#include "Input.h"
#include "GameMode.h"
#include "Cube.h"
#include "Ship.h"
#include "Robot.h"
#include "Spider.h"
#include "Wave.h"
#include "Ufo.h"
#include "Level.h"
#include "SoundEffect.h"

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
		Wave,
		Ufo,
		Spider,
	};
	
	explicit Player() = default;
	explicit Player(const Vector2f& position);
	explicit Player(float x, float y);
	explicit Player(const Player&) = delete;
	explicit Player(Player&&) = delete;

	Player& operator=(const Player&) = default;
	Player& operator=(Player&&) = delete;

	~Player();

	bool IsColliding(Rectf* rect) const;
	bool PressedJumpKey() const;
	bool IsHoldingJumpKey() const;
	bool ReleasedJumpKey() const;
	bool ReleasedJumpKeyMidAir() const;
	Circlef GetShape() const;
	float GetSpeed() const;
	Input* GetInput();
	float GetTerminalVelocity() const;
	float GetFloorPosition() const;
	bool IsGravityFlipped() const;
	Mode GetCurrentMode() const;
	GameMode* GetCurrentGameMode() const;
	bool IsAlive() const;
	bool HasWon() const;

	// setters
	void SetPosition(const Vector2f& position);
	void SetGrounded(bool grounded);
	void SetCollisionPosition(float collisionPosition);
	void SetGravityFlipped(bool flipped);
	void SetAngle(float angle);
	void SetLevel(Level* pLevel);
	void ResetJumpKeyPressed();
	void SetMini(bool mini);
	void Win();

	void ChangeSpeed(SpeedState speed);
	void ChangeMode(Mode mode);

	// physics
	void SetVelocity(const Vector2f& velocity);
	void SetVelocity(float x, float y);
	// end physics

	void Jump(float jumpPower);

	void Draw() const;
	void Update(float deltaTime);

	bool IsHavingOrbEffect();
	void SetHavingOrbEffect(bool isit);

	void InitSpider();

	void Die();
	void Reset();

private:
	Mode m_Mode{ Mode::Cube };
	SpeedState m_SpeedState{ SpeedState::Normal };

	Vector2f m_Position{};
	
	Vector2f m_LastModePosition{};
	Vector2f m_LastModeVelocity{};

	std::vector<GameMode*> m_Modes{};
	Level* m_pLevel{};

	Cube* m_pCubeMode{};
	Ship* m_pShipMode{};
	Robot* m_pRobotMode{};
	Wave* m_pWaveMode{};
	Spider* m_pSpiderMode{};
	Ufo* m_pUfoMode{};

	const float m_FloorPosition{ 100.f };
	float m_CollisionPosition{ 100.f };

	bool m_IsHavingOrbEffect{};

	bool m_IsAlive{ true };
	bool m_HasWon{ false };

	// speeds
	const float m_HalfSpeed{ 418.41f };
	const float m_DefaultSpeed{ 518.81f };
	const float m_DoubleSpeed{ 645.16f };

	const float m_SpeedValues[3]
	{
		m_HalfSpeed,
		m_DefaultSpeed,
		m_DoubleSpeed
	};

	float m_Speed{ m_DefaultSpeed };
	
	bool m_ReleasedJumpMidAir{};

	int m_Direction{ 1 };
	
	Texture* m_pCubeTexture{};
	Texture* m_pShipTexture{};
	Texture* m_pWaveTexture{};
	Texture* m_pSpiderTexture{};
	Texture* m_pUfoTexture{};

	Input* m_pInput{};

	const SDL_Scancode m_JumpKey{ SDL_SCANCODE_SPACE };

	Sprite* m_DeathAnimation{};
	SoundEffect m_DeathSound{ "death sfx.wav" };
	float m_DeathTimer{};
	const float m_DeathTimeDelay{ 1.f };

	void DrawGameMode() const;

	void HandleGameModeState(float deltaTime);
	void HandleMovementState();
	void HandleDeathState(float deltaTime);
	void DrawDeathAnimation() const;

	int GetIndexFrom(Mode mode) const;

	// cleanup
	void CleanUpTextures();
	void CleanUpGamemodes();
};