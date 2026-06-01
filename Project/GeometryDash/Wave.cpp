#include "pch.h"
#include "Wave.h"
#include "Input.h"
#include "Level.h"
#include "utils.h"
#include <iostream>

Wave::Wave(Input* pInput)
    : GameMode(pInput)
{
	SetRadius(Level::GetCellSize() * 0.3f);
}

void Wave::Update(float deltaTime)
{
	GameMode::Update(deltaTime);

    if (PressedJumpKey() || ReleasedJumpKey())
    {
        m_Trail.StartNewSegment(GetPosition());
    }

    m_VerticalMultiplier = IsMini() ? 2 : 1;

    if (!IsHoldingJumpKey())
    {
        m_Direction = -1;
    }

    m_Trail.Update(GetVelocity().x * deltaTime);
}

void Wave::SetMini(bool mini)
{
    GameMode::SetMini(mini);
    m_Trail.StartNewSegment(GetPosition());
}

void Wave::Draw() const
{
    m_Trail.Draw(GetPosition(), false);
	GameMode::Draw();
}

void Wave::ExecuteBehaviour(float deltaTime)
{
    m_Direction = 1;
}

void Wave::HandleRotation(float deltaTime)
{
	const float angle{ atan2f(GetVelocity().y, GetVelocity().x) * (180.f / utils::g_Pi) };

	SetAngle(angle);
}

void Wave::HandleGravity(float deltaTime)
{
 	SetVelocity(GetVelocity().x, GetVelocity().x * m_VerticalMultiplier * m_Direction);

    SetPosition(Vector2f{ GetPosition().x, GetPosition().y + GetVelocity().y * deltaTime });
}

void Wave::Reset()
{
    ClearTrail();
}

void Wave::ClearTrail()
{
    GetTrail().Clear();
    m_Trail.Clear();
}

void Wave::ResetTrail()
{
    GetTrail().Reset(GetPosition());
    m_Trail.Reset(GetPosition());
}
