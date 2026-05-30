#include "pch.h"
#include "Robot.h"
#include "Input.h"
#include "Sprite.h"
#include "utils.h"
#include "Texture.h"
#include "Level.h"
#include <iostream>

Robot::Robot()
	: GameMode()
{
	m_JumpStrength = std::sqrt(2.f * GameMode::GetGravityStrength() * Level::GetCellSize() * 0.75f);

	m_pWalkingSprite = new Sprite{ "robot sheets/walking.png", 4, 12, 1 / 30.f, true };
	m_pJumpingSprite = new Sprite{ "robot sheets/jumping.png", 1, 3, 1 / 2.f, false };
	m_pFallingSprite = new Sprite{ "robot sheets/falling.png", 1, 3, 1 / 2.f, false };
}

Robot::~Robot()
{
	delete m_pWalkingSprite;
	m_pWalkingSprite = nullptr;

	delete m_pJumpingSprite;
	m_pJumpingSprite = nullptr;

	delete m_pFallingSprite;
	m_pFallingSprite = nullptr;
}

void Robot::Draw() const
{
	const Vector2f drawPosition
	{
		GetPosition().x - GetRadius(),
		GetPosition().y - GetRadius()
	};

	m_Trail.Draw(m_PositionReference);

	switch (m_CurrentState)
	{
	case State::Walking:
		m_pWalkingSprite->Draw(drawPosition, 1.2f);
		break;

	case State::Jumping:
		m_pJumpingSprite->Draw(drawPosition, 1.2f);
		break;

	case State::Falling:
		m_pFallingSprite->Draw(drawPosition, 1.2f);
		break;
	}
}

void Robot::Update(float deltaTime, Input* pInput)
{
	GameMode::Update(deltaTime, pInput);

	m_PositionReference = Vector2f{ GetPosition().x + 10.f, GetPosition().y };

	if (ReleasedJumpKey() || (m_JumpTimer >= m_MaxTimeHolding && m_IsJumping))
	{
		ResetJump();
	}

	if (m_CurrentState != State::Walking)
	{
		m_Trail.StartNewSegment(m_PositionReference);
	}

	if (IsOnGround())
	{
		m_Trail.Reset(m_PositionReference);
	}

	m_Trail.Update(GetVelocity().x * deltaTime);

	HandleCurrentState(deltaTime);
}

void Robot::ExecuteBehaviour(float deltaTime)
{
	if (IsOnGround())
	{
		m_IsJumping = true;
		m_JumpTimer += deltaTime;
		SetPosition(Vector2f{ GetPosition().x, GetPosition().y + 1 });
	}

	if (m_IsJumping)
	{
		SetVelocity(GetVelocity().x, m_JumpStrength);
		m_JumpTimer += deltaTime;
	}
}

void Robot::HandleRotation(float deltaTime)
{
	// balls fr fr
}

void Robot::HandleCurrentState(float deltaTime)
{
	if (m_IsJumping)
	{
		m_CurrentState = State::Jumping;
	}

	else if (IsOnGround())
	{
		m_CurrentState = State::Walking;
	}

	else
	{
		m_CurrentState = State::Falling;
	}
	
	switch (m_CurrentState)
	{
	case State::Walking:
		m_pJumpingSprite->Reset();
		m_pFallingSprite->Reset();
		m_pWalkingSprite->Update(deltaTime);
		break;

	case State::Jumping:
		m_pWalkingSprite->Reset();
		m_pFallingSprite->Reset();
		m_pJumpingSprite->Update(deltaTime);
		break;

	case State::Falling:
		m_pWalkingSprite->Reset();
		m_pJumpingSprite->Reset();
		m_pFallingSprite->Update(deltaTime);
		break;
	}
}

void Robot::ResetJump()
{
	m_JumpTimer = 0.f;
	m_IsJumping = false;
}

void Robot::Reset()
{
	ClearTrail();
}

void Robot::ClearTrail()
{
	GetTrail().Clear();
	m_Trail.Clear();
}

void Robot::ResetTrail()
{
	GetTrail().Reset(GetPosition());
	m_Trail.Reset(GetPosition());
}
