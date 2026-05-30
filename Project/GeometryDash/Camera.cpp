#include "pch.h"
#include "Camera.h"
#include <iostream>

Vector2f Camera::m_POSITION{ 0.f, 0.f };
Vector2f Camera::m_DrawPosition{ 0.f, 0.f };
Tween Camera::m_ShakeTween{};
float Camera::m_ScreenWidth{ 1000.f };
float Camera::m_ScreenHeight{ 500.f };

float Camera::m_ShakeAmplitude{ 0.f };
float Camera::m_ShakeDuration{ 0.f };

float Camera::m_TargetYPosition{ 0.f };
bool Camera::m_ShouldFollowY{ true };

Camera::Camera(float screenWidth, float screenHeight)
{
    m_ScreenWidth = screenWidth;
    m_ScreenHeight = screenHeight;
}

void Camera::Update(float deltaTime)
{
    if (!m_ShakeTween.IsCompleted() && m_IsShaking)
    {
        m_DrawPosition = m_ShakeTween.Shake(Camera::m_POSITION, m_ShakeAmplitude, m_ShakeDuration, deltaTime);
    }

    else if (m_ShakeTween.IsCompleted())
    {
        m_IsShaking = false;
        m_DrawPosition.y = Camera::m_POSITION.y;
    }

    if (!m_FollowPlayerTween.IsCompleted() && m_ShouldFollowY)
    {
        Camera::m_POSITION.y = m_FollowPlayerTween.Lerp(Camera::m_POSITION.y, m_TargetYPosition, m_LerpDuration, Ease::OutCubic, deltaTime);
    }

    if (!m_IsShaking)
    {
        m_DrawPosition = Camera::m_POSITION;
    }
}

void Camera::Aim(float levelW, float levelH, const Vector2f& trackCenter)
{
    m_POSITION.x = trackCenter.x - (levelW * 0.33f);

    float currentViewY{ m_TargetYPosition + (m_ScreenHeight / 2.f) };
    float distanceY{ trackCenter.y - currentViewY };

    const float threshold{ m_ScreenHeight / 4.f };

    if (distanceY > threshold)
    {
        m_TargetYPosition += distanceY - threshold;
        m_FollowPlayerTween.StartLerp(m_POSITION.y, m_TargetYPosition, true);
    }

    else if (distanceY < -threshold)
    {
        m_TargetYPosition += distanceY + threshold;
        m_FollowPlayerTween.StartLerp(m_POSITION.y, m_TargetYPosition, true);
    }

    glPushMatrix();
    {
        glTranslatef(-m_DrawPosition.x, -m_DrawPosition.y, 0.f);
    }
}

void Camera::Reset()
{
	glPopMatrix();
}

void Camera::Move(const Vector2f& velocity)
{
	m_POSITION += velocity;
}

void Camera::Move(float x, float y)
{
	Move(Vector2f{ x, y });
}

float Camera::GetScreenWidth()
{
    return m_ScreenWidth;
}

float Camera::GetScreenHeight()
{
    return m_ScreenHeight;
}

void Camera::ResetTargetYPosition()
{
    m_TargetYPosition = Camera::m_POSITION.y;
}

void Camera::SetFollowY(bool shouldYou)
{
    m_ShouldFollowY = shouldYou;
}

void Camera::Shake(float amplitude, float duration)
{
    m_ShakeAmplitude = amplitude;
    m_ShakeDuration = duration;

    m_IsShaking = true;

    m_ShakeTween.StartLerp(m_POSITION, true);

    m_ShakeTween.tweenProgress = 0.f;
    m_ShakeTween.completedTween = false;
}