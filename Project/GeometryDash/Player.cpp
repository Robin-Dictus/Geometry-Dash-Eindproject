#include "pch.h"
#include "Player.h"
#include "utils.h"
#include "Texture.h"
#include "Camera.h"
#include "Level.h"
#include "Spider.h"
#include "Sprite.h"
#include <iostream>

#pragma region Init + end

Player::Player(const Vector2f& position)
	: m_Position{ position }
{
	m_pCubeTexture = new Texture{ "Player.png" };
	m_pShipTexture = new Texture{ "ship.png" };
	m_pWaveTexture = new Texture{ "wave.png" };
	m_pUfoTexture = new Texture{ "ufo.png" };

	m_DeathAnimation = new Sprite{ "death animation.png", 4, 10, 1 / 24.f, false };

	m_pInput = new Input{};

	m_pCubeMode = new Cube{ m_pInput };
	m_pCubeMode->SetTexture(m_pCubeTexture);
	m_pCubeMode->SetPosition(position);
	
	m_pShipMode = new Ship{ m_pInput };
	m_pShipMode->SetTexture(m_pShipTexture);
	m_pShipMode->SetPosition(position);
	
	m_pRobotMode = new Robot{ m_pInput };
	m_pRobotMode->SetTexture(m_pCubeTexture);
	m_pRobotMode->SetPosition(position);
	
	m_pWaveMode = new Wave{ m_pInput };
	m_pWaveMode->SetTexture(m_pWaveTexture);
	m_pWaveMode->SetPosition(position);
	
	m_pUfoMode = new Ufo{ m_pInput };
	m_pUfoMode->SetTexture(m_pUfoTexture);
	m_pUfoMode->SetPosition(position);

	m_Modes.push_back(m_pCubeMode);
	m_Modes.push_back(m_pShipMode);
	m_Modes.push_back(m_pRobotMode);
	m_Modes.push_back(m_pWaveMode);
	m_Modes.push_back(m_pUfoMode);
}

Player::Player(float x, float y)
	: Player(Vector2f{ x, y })
{

}

Player::~Player()
{
	CleanUpGamemodes();
	m_Modes.clear();

	delete m_pInput;
	m_pInput = nullptr;

	delete m_DeathAnimation;
	
	CleanUpTextures();
}

void Player::InitSpider()
{
	m_pSpiderTexture = new Texture{ "spider.png" };
	m_pSpiderMode = new Spider{ m_pLevel, m_pInput };
	m_pSpiderMode->SetTexture(m_pSpiderTexture);
	m_Modes.push_back(m_pSpiderMode);
}

#pragma endregion Init + end

#pragma region Getters

bool Player::IsColliding(Rectf* rect) const
{
	return utils::IsOverlapping(*rect, GetShape());
}

bool Player::PressedJumpKey() const
{
	return m_pInput->GetKeyDown(m_JumpKey) || m_pInput->GetMouseButtonDown(SDL_BUTTON_LEFT) || m_pInput->GetKeyDown(SDL_SCANCODE_UP);
}

bool Player::IsHoldingJumpKey() const
{
	return m_pInput->GetKey(m_JumpKey) || m_pInput->GetMouseButton(SDL_BUTTON_LEFT) || m_pInput->GetKey(SDL_SCANCODE_UP);
}

bool Player::ReleasedJumpKey() const
{
	return m_pInput->GetKeyUp(m_JumpKey) || m_pInput->GetMouseButtonUp(SDL_BUTTON_LEFT) || m_pInput->GetKeyUp(SDL_SCANCODE_UP);
}

Circlef Player::GetShape() const
{
	const Circlef shape
	{
		m_Position.x,
		m_Position.y,
		GetCurrentGameMode()->GetRadius()
	};

	return shape;
}

float Player::GetSpeed() const
{
	return m_Speed;
}

Input* Player::GetInput()
{
	return m_pInput;
}

bool Player::ReleasedJumpKeyMidAir() const
{
	return m_ReleasedJumpMidAir;
}

bool Player::IsGravityFlipped() const
{
	return GetCurrentGameMode()->IsGravityFlipped();
}

int Player::GetIndexFrom(Mode mode) const
{
	return static_cast<int>(mode);
}

Player::Mode Player::GetCurrentMode() const
{
	return m_Mode;
}

GameMode* Player::GetCurrentGameMode() const
{
	return m_Modes[GetIndexFrom(m_Mode)];
}

float Player::GetFloorPosition() const
{
	return GetCurrentGameMode()->GetFloorPosition();
}

bool Player::IsHavingOrbEffect()
{
	return m_IsHavingOrbEffect;
}

bool Player::IsAlive() const
{
	return m_IsAlive;
}

bool Player::HasWon() const
{
	return m_HasWon;
}

#pragma endregion Getters

#pragma region Setters

void Player::SetPosition(const Vector2f& position)
{
	m_Position = position;

	for (GameMode* mode : m_Modes)
	{
		mode->SetPosition(position);
	}
}

void Player::SetCollisionPosition(float collisionPosition)
{
	for (GameMode* mode : m_Modes)
	{
		mode->SetCollisionPosition(collisionPosition);
	}
}

void Player::SetGravityFlipped(bool flipped)
{
	for (GameMode* mode : m_Modes)
	{
		mode->SetGravityFlipped(flipped);
	}
}

void Player::SetAngle(float angle)
{
	for (GameMode* mode : m_Modes)
	{
		mode->SetAngle(angle);
	}
}

void Player::SetGrounded(bool grounded)
{
	for (GameMode* mode : m_Modes)
	{
		mode->SetGrounded(grounded);
	}
}

void Player::SetHavingOrbEffect(bool isit)
{
	m_IsHavingOrbEffect = isit;
}

void Player::SetLevel(Level* pLevel)
{
	m_pLevel = pLevel;
}

void Player::SetMini(bool mini)
{
	for (GameMode* mode : m_Modes)
	{
		mode->SetMini(mini);
	}
}

void Player::ChangeSpeed(SpeedState speed)
{
	m_SpeedState = speed;
	HandleMovementState();
}

#pragma endregion Setters

void Player::Draw() const
{
	if (m_IsAlive)
	{
		DrawGameMode();
	}

	else
	{
		DrawDeathAnimation();
	}
}

void Player::Update(float deltaTime)
{
	if (m_IsAlive)
	{
		if (!m_HasWon)
		{
			HandleGameModeState(deltaTime);

			bool onGround{ GetCurrentGameMode()->IsOnGround() };

			if (onGround)
			{
				m_IsHavingOrbEffect = false;
				m_ReleasedJumpMidAir = false;
			}

			if (!IsHoldingJumpKey() && !onGround)
			{
				m_ReleasedJumpMidAir = true;
			}
		}
	}

	else
	{
		HandleDeathState(deltaTime);
	}
}

void Player::Jump(float jumpPower)
{
	if (IsGravityFlipped())
	{
		GetCurrentGameMode()->SetVelocity(GetSpeed(), -jumpPower);
	}

	else
	{
		GetCurrentGameMode()->SetVelocity(GetSpeed(), jumpPower);
	}
}

void Player::ResetJumpKeyPressed()
{
	m_ReleasedJumpMidAir = false;
}

#pragma region Physics + collisions

void Player::SetVelocity(const Vector2f& velocity)
{
	GetCurrentGameMode()->SetVelocity(velocity);
}

void Player::SetVelocity(float x, float y)
{
	const Vector2f velocity{ x, y };

	SetVelocity(velocity);
}

#pragma region Force physics

float Player::GetTerminalVelocity() const
{
	return GetCurrentGameMode()->GetTerminalVelocity();
}

#pragma endregion Force physics

#pragma endregion Physics + collisions

#pragma region State machine type shi

void Player::ChangeMode(Mode mode)
{
	if (mode != m_Mode)
	{
		GameMode* currentGamemode{ GetCurrentGameMode() };

		currentGamemode->ClearTrail();

		m_LastModePosition = currentGamemode->GetPosition();
		m_LastModeVelocity = currentGamemode->GetVelocity();

		Mode lastMode{ m_Mode };
		m_Mode = mode;

		currentGamemode = GetCurrentGameMode();

		currentGamemode->ClearTrail();
		
		currentGamemode->SetPosition(m_LastModePosition);
		currentGamemode->ResetTrail();

		currentGamemode->SetVelocity(m_LastModeVelocity);

		if (lastMode == Mode::Wave)
		{
			currentGamemode->SetVelocity(0.f, 0.f);
		}
		
		m_pRobotMode->ResetJump();

		Camera::SetFollowY(mode == Mode::Cube || mode == Mode::Robot);
	}
}

void Player::HandleMovementState()
{
	int index{ static_cast<int>(m_SpeedState) };
	m_Speed = m_SpeedValues[index];

	const float speedScaling{ Level::GetCellSize() / 50.f };

	m_Speed *= m_Direction * speedScaling;
}

void Player::HandleGameModeState(float deltaTime)
{
	SetPosition(GetCurrentGameMode()->GetPosition());

	GetCurrentGameMode()->SetVelocity(GetSpeed(), GetCurrentGameMode()->GetVelocity().y);
	GetCurrentGameMode()->Update(deltaTime);
}

void Player::HandleDeathState(float deltaTime)
{
	m_DeathAnimation->Update(deltaTime);
	m_DeathTimer += deltaTime;

	if (m_DeathTimer >= m_DeathTimeDelay)
	{
		m_DeathTimer = 0.f;

		m_pLevel->Reset();
	}
}

void Player::DrawDeathAnimation() const
{
	if (!m_DeathAnimation->IsCompleted())
	{
		const float radius{ GetShape().radius * 4.f };

		glPushMatrix();
		{
			glTranslatef(-radius, -radius, 0.f);
			m_DeathAnimation->Draw(m_Position, radius * 2, radius * 2);
		}

		glPopMatrix();
	}
}

void Player::DrawGameMode() const
{
	GetCurrentGameMode()->Draw();
}

void Player::Win()
{
	m_HasWon = true;
	m_Speed = 0.f;
}

#pragma endregion State machine type shi

void Player::Die()
{
	m_IsAlive = false;

	for (GameMode* mode : m_Modes)
	{
		mode->Reset();
	}

	m_DeathAnimation->Reset();
	m_DeathSound.Play(0);

	m_Speed = 0.f;
}

void Player::Reset()
{
	m_IsAlive = true;

	ChangeSpeed(SpeedState::Normal);

	for (GameMode* mode : m_Modes)
	{
		mode->Reset();
	}

	SetMini(false);
	m_HasWon = false;
}

#pragma region Cleanup

void Player::CleanUpTextures()
{
	delete m_pCubeTexture;
	m_pCubeTexture = nullptr;

	delete m_pShipTexture;
	m_pShipTexture = nullptr;

	delete m_pWaveTexture;
	m_pWaveTexture = nullptr;

	delete m_pUfoTexture;
	m_pUfoTexture = nullptr;

	delete m_pSpiderTexture;
	m_pSpiderTexture = nullptr;
}

void Player::CleanUpGamemodes()
{
	for (GameMode* pMode : m_Modes)
	{
		delete pMode;

		pMode = nullptr;
	}
}

#pragma endregion Cleanup