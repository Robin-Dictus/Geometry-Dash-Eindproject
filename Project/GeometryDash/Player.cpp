#include "pch.h"
#include "Player.h"
#include "utils.h"
#include "Texture.h"
#include "Camera.h"
#include "Level.h"
#include <iostream>

#pragma region Init + end

Player::Player(const Vector2f& position)
	:
	m_Position{ position }
{
	m_pCubeTexture = new Texture{ "Player.png" };
	m_pShipTexture = new Texture{ "ship.png" };
	m_pWaveTexture = new Texture{ "wave.png" };

	m_pInput = new Input{};

	m_pCubeMode = new Cube{};
	m_pCubeMode->SetTexture(m_pCubeTexture);
	m_pCubeMode->SetPosition(position);
	
	m_pShipMode = new Ship{};
	m_pShipMode->SetTexture(m_pShipTexture);
	m_pShipMode->SetPosition(position);
	
	m_pRobotMode = new Robot{};
	m_pRobotMode->SetTexture(m_pCubeTexture);
	m_pRobotMode->SetPosition(position);
	
	m_pWaveMode = new Wave{};
	m_pWaveMode->SetTexture(m_pWaveTexture);
	m_pWaveMode->SetPosition(position);

	m_Modes.push_back(m_pCubeMode);
	m_Modes.push_back(m_pShipMode);
	m_Modes.push_back(m_pRobotMode);
	m_Modes.push_back(m_pWaveMode);
}

Player::Player(float x, float y)
	:
	Player(Vector2f{ x, y })
{

}

Player::~Player()
{
	for (GameMode* pMode : m_Modes)
	{
		delete pMode;
	}

	m_Modes.clear();

	delete m_pInput;
	m_pInput = nullptr;

	delete m_pCubeTexture;
	m_pCubeTexture = nullptr;

	delete m_pShipTexture;
	m_pShipTexture = nullptr;

	delete m_pWaveTexture;
	m_pWaveTexture = nullptr;

	m_pCubeMode = nullptr;
	m_pShipMode = nullptr;
	m_pRobotMode = nullptr;
	m_pWaveMode = nullptr;
}

#pragma endregion Init + end

#pragma region Getters

bool Player::IsColliding(Rectf* rect) const
{
	return utils::IsOverlapping(*rect, GetShape());
}

bool Player::PressedJumpKey() const
{
	return m_pInput->GetKeyDown(m_JumpKey) || m_pInput->GetMouseButtonDown(SDL_BUTTON_LEFT);
}

bool Player::IsHoldingJumpKey() const
{
	return m_pInput->GetKey(m_JumpKey) || m_pInput->GetMouseButton(SDL_BUTTON_LEFT);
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

#pragma endregion Setters

void Player::Draw() const
{
	DrawGameMode();
}

void Player::Update(float deltaTime)
{
	HandleGameModeState(deltaTime);

	if (!m_pInput->GetKey(m_JumpKey) && !m_pInput->GetMouseButton(SDL_BUTTON_LEFT))
	{
		m_ReleasedJumpMidAir = true;
	}

	m_pInput->Update();

}

void Player::Jump(float jumpPower)
{
	GetCurrentGameMode()->SetVelocity(GetSpeed(), -jumpPower);
}

void Player::ResetJumpKeyPressed()
{
	m_ReleasedJumpMidAir = false;
}

#pragma region Physics + collisions

void Player::SetVelocity(const Vector2f& velocity)
{
	GetCurrentGameMode()->SetVelocity(velocity);
	m_Velocity = velocity;
}

void Player::SetVelocity(float x, float y)
{
	const Vector2f velocity{ x, y };

	SetVelocity(velocity);
}

#pragma region Force physics

void Player::AddForce(const Vector2f& dir, float deltaTime)
{
	m_Velocity += dir * deltaTime;
}

void Player::AddForce(float x, float y, float deltaTime)
{
	AddForce(Vector2f{ x, y }, deltaTime);
}

void Player::AddForceImpulse(const Vector2f& dir)
{
	m_Velocity += dir;
}

void Player::AddForceImpulse(float x, float y)
{
	AddForceImpulse(Vector2f{ x, y });
}

float Player::GetTerminalVelocity() const
{
	return GetCurrentGameMode()->GetTerminalVelocity();
}

#pragma endregion Force physics

#pragma endregion Physics + collisions

#pragma region State machine type shi

void Player::ChangeMode(Mode mode)
{
	GameMode* currentGamemode{ GetCurrentGameMode() };

	m_LastModePosition = currentGamemode->GetPosition();
	m_LastModeVelocity = currentGamemode->GetVelocity();

	m_Mode = mode;

	currentGamemode = GetCurrentGameMode();

	currentGamemode->SetPosition(m_LastModePosition);
	currentGamemode->SetVelocity(m_LastModeVelocity);

	m_pRobotMode->ResetJump();
}

void Player::HandleMovementState()
{
	switch (m_SpeedState)
	{
	case SpeedState::Half:
		m_Speed = m_SpeedValues[0];
		break;

	case SpeedState::Normal:
		m_Speed = m_SpeedValues[1];
		break;

	case SpeedState::Double:
		m_Speed = m_SpeedValues[2];
		break;
	}

	m_Speed *= m_Direction;
}

void Player::HandleGameModeState(float deltaTime)
{
	SetPosition(GetCurrentGameMode()->GetPosition());

	GetCurrentGameMode()->SetVelocity(GetSpeed(), GetCurrentGameMode()->GetVelocity().y);
	GetCurrentGameMode()->Update(deltaTime, m_pInput);
}

void Player::DrawGameMode() const
{
	GetCurrentGameMode()->Draw();
}

#pragma endregion State machine type shi