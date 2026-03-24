#include "pch.h"
#include "utils.h"
#include "GameMode.h"
#include "Camera.h"
#include "Input.h"
#include "Texture.h"

const SDL_Scancode GameMode::m_JumpKey{ SDL_SCANCODE_SPACE };

GameMode::GameMode()
{
}

GameMode::~GameMode()
{
}

void GameMode::Update(float deltaTime, Input* pInput)
{
	HandleInput(pInput, deltaTime);

	m_IsOnGround = IsOnGround();
	
	HandleGravity(deltaTime);

	HandleCameraMovement(deltaTime);
	HandleRotation(deltaTime);
}

void GameMode::HandleInput(Input* pInput, float deltaTime)
{
	if (pInput->GetKey(m_JumpKey) || pInput->GetMouseButton(SDL_BUTTON_LEFT))
	{
		ExecuteBehaviour(deltaTime);
	}
}

void GameMode::Draw() const
{
	if (m_pTexture)
	{
		glPushMatrix();
		{
			glTranslatef(GetPosition().x, GetPosition().y, 0.f);
			glRotatef(GetAngle(), 0.f, 0.f, 1.f);

			const float targetHeight{ GetRadius() * 2.f };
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

void GameMode::SetRadius(float radius)
{
	m_Radius = radius;
}

void GameMode::SetPosition(const Vector2f& position)
{
	m_Position = position;
}

Vector2f GameMode::GetPosition() const
{
	return m_Position;
}

void GameMode::HandleCameraMovement(float deltaTime)
{
	const float playerY{ m_Position.y };

	m_Position.y += m_Velocity.y * deltaTime;

	const float deltaY{ m_Position.y - Camera::m_POSITION.y };
	const float scrollThreshold{ 400.f };

	Camera::Move(-m_Velocity.x * deltaTime, 0.f);

	if (deltaY > scrollThreshold || deltaY < -scrollThreshold)
	{
		Camera::Move(0.f, -m_Velocity.y * deltaTime);

		m_Position.y -= m_Velocity.y * deltaTime;
	}
}

void GameMode::HandleGravity(float deltaTime)
{
	if (!m_IsOnGround)
	{
		if (m_GravityIsFlipped)
		{
			m_Velocity.y += m_GravityStrength * deltaTime;
		}

		else
		{
			m_Velocity.y -= m_GravityStrength * deltaTime;
		}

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

			m_Position.y = m_CollisionYPosition - m_Radius;
		}

		else
		{
			if (m_Velocity.y < 0)
			{
				m_Velocity.y = 0.f;
			}

			m_Position.y = m_CollisionYPosition + m_Radius;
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

bool GameMode::IsOnGround()
{
	if (!m_GravityIsFlipped && m_Velocity.y > 0.1f)
	{
		return false;
	}

	if (m_GravityIsFlipped && m_Velocity.y < -0.1f)
	{
		return false;
	}

	if (m_GravityIsFlipped)
	{
		if (m_Position.y + m_Radius >= m_CollisionYPosition)
		{
			return true;
		}
	}
	else
	{
		if (m_Position.y - m_Radius <= m_FloorPosition)
		{
			m_CollisionYPosition = m_FloorPosition;
			return true;
		}

		if (m_Position.y - m_Radius <= m_CollisionYPosition)
		{
			return true;
		}
	}

	return false;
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
	m_GravityIsFlipped = flipped;
}

#pragma endregion Setters