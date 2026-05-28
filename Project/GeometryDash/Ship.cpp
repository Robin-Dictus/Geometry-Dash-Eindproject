#include "pch.h"
#include "Ship.h"
#include "utils.h"
#include "Level.h"
#include "Input.h"
#include <iostream>

Ship::Ship()
    : GameMode()
{
    UpdateParticleSystem();
	SetGravityStrength(GameMode::GetGravityStrength() / 2);
}

void Ship::Update(float deltaTime, Input* pInput)
{
    GameMode::Update(deltaTime, pInput);

    m_ParticleSystem.Update(deltaTime);

    SetHavingEffect(false);

    m_ParticleSystem.SetStartPosition(Vector2f{ GetPosition().x, GetPosition().y - 10.f });

    m_Trail.StartNewSegment(GetPosition());

    m_Trail.Update(GetVelocity().x * deltaTime);
}

void Ship::Draw() const
{
    m_Trail.Draw(GetPosition());

    glPushMatrix();
    {
        m_ParticleSystem.Draw();
    }
    glPopMatrix();

    GameMode::Draw();
}

void Ship::HandleGravity(float deltaTime)
{
    if (!IsOnGround())
    {
        SetVelocity(GetVelocity().x, GetVelocity().y - (GetGravityStrength() / 2) * deltaTime * GetGravityScale());
    }

    if (GetVelocity().y < m_TerminalGravity)
    {
        SetVelocity(GetVelocity().x, m_TerminalGravity);
    }

    if (GetVelocity().y > m_TerminalFlying)
    {
        SetVelocity(GetVelocity().x, m_TerminalFlying);
    }

    SetPosition(Vector2f{ GetPosition().x, GetPosition().y + GetVelocity().y * deltaTime });
}

void Ship::ExecuteBehaviour(float deltaTime)
{
    SetVelocity(GetVelocity().x, GetVelocity().y + m_RiseStrength * deltaTime);
}

void Ship::HandleRotation(float deltaTime)
{
    const float angleThreshold{ 1.5f };
    const Vector2f velNormal{ GetVelocity().Normalized() };

    const float toRad{ utils::g_Pi / 180.f };
    const float targetAngle{ atan2f(velNormal.y, velNormal.x) / toRad / angleThreshold };

    if (m_RotationTweening.IsCompleted())
    {
        m_RotationTweening.StartLerp(GetAngle(), targetAngle, true);
    };

    float currentAngle{ GetAngle() };

    float newAngle{ m_RotationTweening.Lerp(currentAngle, targetAngle, m_TweenDuration, Ease::Linear, deltaTime) };

    if (IsOnGround())
    {
        SetAngle(newAngle);
    }
    
    else
    {
        SetAngle(targetAngle);
    }
}

void Ship::Reset()
{
    ClearTrail();
}

void Ship::ClearTrail()
{
    GetTrail().Clear();
    m_Trail.Clear();
}

void Ship::ResetTrail()
{
    GetTrail().Reset(GetPosition());
    m_Trail.Reset(GetPosition());
}

void Ship::UpdateParticleSystem()
{
    const Vector2f direction{ -1.f, 0.f };
    const Vector2f position{ GetPosition() };

    const Color4f color{ 1.f, 0.5f, 0.f, 1.f };

    const float duration{ 0.3f };
    const float length{ Level::GetCellSize() * 0.5f };
    const float frequency{ 150.f };
    const float rotation{ 0.f };

    const int maxAngle{ 20 };

    m_ParticleSystem = SpreadParticleSystem{ direction, position, color, duration, length, frequency, rotation, maxAngle };
}