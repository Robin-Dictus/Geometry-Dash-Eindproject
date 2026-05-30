#include "pch.h"
#include "utils.h"
#include "GameMode.h"
#include "Camera.h"
#include "Input.h"
#include "Texture.h"
#include "Level.h"
#include <iostream>

float GameMode::m_GRAVITYSTRENGTH{ 3888.f };
const SDL_Scancode GameMode::m_JumpKey{ SDL_SCANCODE_SPACE };

GameMode::GameMode()
{
	const float scaling{ Level::GetCellSize() / 50.f };

	m_GravityStrength = m_GRAVITYSTRENGTH * scaling;

	m_TerminalVelocity = -1000.f * scaling;

	m_Radius = Level::GetCellSize() / 2;
	m_DefaultRadius = m_Radius;
	m_MiniRadius = m_Radius * 0.66f;
}

GameMode::~GameMode()
{
}

GameMode& GameMode::operator=(GameMode& other)
{
	return other;
}

void GameMode::Update(float deltaTime, Input* pInput)
{
	m_pInput = pInput;

	if (m_IsMini)
	{
		m_Radius = m_MiniRadius;
	}

	else
	{
		m_Radius = m_DefaultRadius;
	}

	m_Position.x += GetVelocity().x * deltaTime;
	
	if (IsOnGround())
	{
		m_Position.y = m_CollisionYPosition + (m_Radius * GetGravityScale());

		m_IsHavingEffect = false;
	}

	if (IsHavingEffect())
	{
		m_EffectTrail.StartNewSegment(GetPosition());
		m_EffectTrail.Update(m_Velocity.x * deltaTime);
	}

	else
	{
		m_EffectTrail.Reset(GetPosition());
	}

	HandleInput(pInput, deltaTime);
	HandleGravity(deltaTime);

	HandleRotation(deltaTime);

}

void GameMode::HandleInput(Input* pInput, float deltaTime)
{
	if (IsHoldingJumpKey() && m_CanJumpOnHold)
	{
		ExecuteBehaviour(deltaTime);
	}

	if (ReleasedJumpKey() && !m_CanJumpOnHold)
	{
		m_CanJumpOnHold = true;
	}
}

void GameMode::BlockJumpOnHold()
{
	m_CanJumpOnHold = false;
}

void GameMode::Reset()
{
	m_IsHavingEffect = false;
	m_EffectTrail.Clear();
}

Trail& GameMode::GetTrail()
{
	return m_EffectTrail;
}

void GameMode::ClearTrail()
{
	m_EffectTrail.Clear();
}

void GameMode::ResetTrail()
{
	m_EffectTrail.Reset(GetPosition());
}

void GameMode::Draw() const
{
	if (m_pTexture)
	{
		DrawTrail();

		glPushMatrix();
		{
			glTranslatef(GetPosition().x, GetPosition().y, 0.f);
			glRotatef(GetAngle(), 0.f, 0.f, 1.f);

			const float targetHeight{ m_Radius * 2.f };
			const float scale{ targetHeight / m_pTexture->GetHeight() };

			const float drawWidth{ m_pTexture->GetWidth() * scale };
			const float drawHeight{ targetHeight };

			glTranslatef(-drawWidth / 2.f, -drawHeight / 2.f, 0.f);

			const Rectf drawRect
			{
				0.f,
				0.f,
				drawWidth,
				drawHeight
			};

			m_pTexture->Draw(drawRect);
		}
		glPopMatrix();
	}
}

void GameMode::DrawTrail() const
{
	m_EffectTrail.Draw(GetPosition());
}

void GameMode::SetRadius(float radius)
{
	m_Radius = radius;
	m_DefaultRadius = m_Radius;
	m_MiniRadius = m_Radius * 0.66f;
}

void GameMode::SetPosition(const Vector2f& position)
{
	m_Position = position;
}

float GameMode::GetGravityStrength()
{
	const float scaling{ Level::GetCellSize() / 50.f };

	return m_GRAVITYSTRENGTH * scaling;
}

Vector2f GameMode::GetPosition() const
{
	return m_Position;
}

void GameMode::HandleGravity(float deltaTime)
{
	if (!m_IsOnGround)
	{
		m_Velocity.y -= m_GravityStrength * deltaTime * GetGravityScale();

		m_Position.y += m_Velocity.y * deltaTime;
	}

	else
	{
		if (m_GravityIsFlipped)
		{
			if (m_Velocity.y > 0)
			{
				m_Velocity.y = 0.f;
			}
		}

		else
		{
			if (m_Velocity.y < 0)
			{
				m_Velocity.y = 0.f;
			}
		}
	}
}

#pragma region Getters

bool GameMode::IsGravityFlipped() const
{
	return m_GravityIsFlipped;
}

float GameMode::GetAngle() const
{
	return m_CurrentAngle;
}

bool GameMode::IsOnGround() const
{
	return m_IsOnGround;
}

int GameMode::GetGravityScale() const
{
	if (m_GravityIsFlipped)
	{
		return -1;
	}

	return 1;
}

Vector2f GameMode::GetVelocity() const
{
	return m_Velocity;
}

float GameMode::GetRadius() const
{
	return m_Radius;
}

Texture* GameMode::GetTexture() const
{
	return m_pTexture;
}

float GameMode::GetTerminalVelocity() const
{
	return m_TerminalVelocity;
}

SDL_Scancode GameMode::GetJumpKey() const
{
	return m_JumpKey;
}

float GameMode::GetFloorPosition() const
{
	return m_FloorPosition;
}

bool GameMode::IsHoldingJumpKey() const
{
	bool holdingSpace{ m_pInput->GetKey(SDL_SCANCODE_SPACE) };
	bool holdingUp{ m_pInput->GetKey(SDL_SCANCODE_UP) };
	bool holdingMousePrim{ m_pInput->GetMouseButton(SDL_BUTTON_LEFT) };

	return holdingSpace || holdingUp || holdingMousePrim;
}

bool GameMode::PressedJumpKey() const
{
	bool pressedSpace{ m_pInput->GetKeyDown(SDL_SCANCODE_SPACE) };
	bool pressedUp{ m_pInput->GetKeyDown(SDL_SCANCODE_UP) };
	bool pressedMousePrim{ m_pInput->GetMouseButtonDown(SDL_BUTTON_LEFT) };

	return pressedSpace || pressedUp || pressedMousePrim;
}

bool GameMode::ReleasedJumpKey() const
{
	bool releasedSpace{ m_pInput->GetKeyUp(SDL_SCANCODE_SPACE) };
	bool releasedUp{ m_pInput->GetKeyUp(SDL_SCANCODE_UP) };
	bool releasedMousePrim{ m_pInput->GetMouseButtonUp(SDL_BUTTON_LEFT) };

	return releasedSpace || releasedUp || releasedMousePrim;
}

bool GameMode::IsMini() const
{
	return m_IsMini;
}

bool GameMode::IsHavingEffect() const
{
	return m_IsHavingEffect;
}

#pragma endregion Getters

#pragma region Setters

void GameMode::SetGravityStrength(float strength)
{
	m_GravityStrength = strength;
}

void GameMode::SetTexture(Texture* texture)
{
	m_pTexture = texture;
}

void GameMode::SetGrounded(bool grounded)
{
	m_IsOnGround = grounded;
}

void GameMode::SetAngle(float angle)
{
	m_CurrentAngle = angle;
}

void GameMode::SetVelocity(float x, float y)
{
	SetVelocity(Vector2f{ x, y });
}

void GameMode::SetVelocity(const Vector2f& velocity)
{
	m_Velocity = velocity;
}

void GameMode::SetCollisionPosition(float collisionPosition)
{
	m_CollisionYPosition = collisionPosition;
}

void GameMode::SetGravityFlipped(bool flipped)
{
	if (m_GravityIsFlipped != flipped)
	{
		m_Velocity.y *= 0.1f;
	}

	m_GravityIsFlipped = flipped;
}

void GameMode::SetMini(bool mini)
{
	m_IsMini = mini;
}

void GameMode::SetHavingEffect(bool experiencingEffect)
{
	m_IsHavingEffect = experiencingEffect;
}

#pragma endregion Setters