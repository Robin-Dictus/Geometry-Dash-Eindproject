#include "pch.h"
#include "Wave.h"
#include "Input.h"
#include "Level.h"
#include "utils.h"
#include <iostream>

Wave::Wave()
{
	SetRadius(15.f);
}

void Wave::Update(float deltaTime, Input* pInput)
{
	GameMode::Update(deltaTime, pInput);

    if (pInput->GetKeyDown(SDL_SCANCODE_SPACE) || pInput->GetKeyUp(SDL_SCANCODE_SPACE))
    {
        m_Trail.StartNewSegment(GetPosition());
    }

    if (pInput->GetKeyUp(GetJumpKey()))
    {
        m_VerticalDirection = -1;
    }

    m_Trail.Update(GetVelocity().x * deltaTime);
}

void Wave::Draw() const
{
    m_Trail.Draw(GetPosition());
	GameMode::Draw();
}

void Wave::ExecuteBehaviour(float deltaTime)
{
	m_VerticalDirection = 1;
}

void Wave::HandleRotation(float deltaTime)
{
	const float angle{ atan2f(GetVelocity().y, GetVelocity().x) * (180.f / utils::g_Pi) };

	SetAngle(angle);
}

void Wave::HandleGravity(float deltaTime)
{
	SetVelocity(GetVelocity().x, GetVelocity().x * m_VerticalDirection);
}