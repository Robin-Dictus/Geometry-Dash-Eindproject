#include "pch.h"
#include "Ship.h"
#include "utils.h"
#include <iostream>

Ship::Ship()
{
	SetGravityStrength(1000.f);
}

void Ship::ExecuteBehaviour(float deltaTime)
{
	SetVelocity(GetVelocity().x, GetVelocity().y + m_RiseStrength * deltaTime);
}

void Ship::HandleRotation(float deltaTime)
{
    const float angleThreshold{ 1.5f };
    const Vector2f velNormal{ GetVelocity().Normalized() };
    const float targetAngle{ atan2f(velNormal.y, velNormal.x) * (180.f / utils::g_Pi) / angleThreshold };

    if (m_RotationTweening.IsCompleted())
    {
        m_RotationTweening.StartLerp(GetAngle(), targetAngle, true);
    };

    const float newAngle{ m_RotationTweening.Lerp(GetAngle(), targetAngle, m_TweenDuration, Ease::InSine, deltaTime) };

    if (IsOnGround())
    {
        SetAngle(newAngle);
    }
    
    else
    {
        SetAngle(targetAngle);
    }
}