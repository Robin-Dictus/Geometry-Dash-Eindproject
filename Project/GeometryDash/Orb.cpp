#include "pch.h"
#include "Orb.h"
#include "Sprite.h"
#include "utils.h"
#include "Level.h"
#include "Camera.h"
#include "Mouse.h"
#include "Texture.h"
#include <iostream>

float Orb::m_Radius{};

#pragma region Init + end

Orb::Orb(const Vector2f& position, Texture* texture)
	:
	m_Position{ position },
	m_pTexture{ texture }
{
	m_Radius = Level::GetCellSize();
	m_pInput = new Input{};
	m_OffsetToCamX = m_Position.x - Camera::m_POSITION.x;
	m_OffsetToCamY = m_Position.y - Camera::m_POSITION.y;
}

Orb::~Orb()
{
    delete m_pInput;
}

#pragma endregion Init + end

void Orb::Reset()
{
	m_IsTriggered = false;
}

#pragma region Getters

Vector2f Orb::GetPosition() const
{
	return m_Position;
}

#pragma endregion Getters

#pragma region Setters

void Orb::SetPosition(const Vector2f& position)
{
	m_Position = position;
}

void Orb::SetInput(Input* input)
{
	delete m_pInput;
	m_pInput = input;
}

#pragma endregion Setters

#pragma region Running logic

void Orb::Draw() const
{
	const Rectf drawRect
	{
		m_Position.x,
		m_Position.y,
		m_Radius,
		m_Radius
	};

	m_pTexture->Draw(drawRect);
}

void Orb::Update(float deltaTime)
{
	m_Position.x = Camera::m_POSITION.x + m_OffsetToCamX;
	m_Position.y = Camera::m_POSITION.y + m_OffsetToCamY;

	HandleInput();

	m_pInput->Update();
}

void Orb::ExecuteEffect()
{
}

void Orb::SetTexture(Texture* texture)
{
	m_pTexture = texture;
}

void Orb::SetLevel(Level* level)
{
	m_pLevel = level;
}

Texture* Orb::GetTexture() const
{
	return m_pTexture;
}

Level* Orb::GetLevel() const
{
	return m_pLevel;
}

void Orb::DeleteTexture()
{
	delete m_pTexture;
}

void Orb::HandleInput()
{
    const Circlef shape
    {
        m_Position.x + m_Radius / 2,
        m_Position.y + m_Radius / 2,
        m_Radius / 2
    };
	
	Player* player{ m_pLevel->GetPlayer() };

	bool isOverlapping{ utils::IsOverlapping(m_pLevel->GetPlayer()->GetShape(), shape) };
	bool isButtonDown{ m_pLevel->GetPlayer()->ReleasedJumpKeyMidAir() && m_pLevel->GetPlayer()->IsHoldingJumpKey() };

    if (isOverlapping && isButtonDown && !m_IsTriggered)
    {
        m_IsTriggered = true;
        ExecuteEffect();
		
		player->ResetJumpKeyPressed();
    }
}

#pragma endregion Running logic