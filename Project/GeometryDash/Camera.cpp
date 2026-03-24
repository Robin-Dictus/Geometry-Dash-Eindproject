#include "pch.h"
#include "Camera.h"

Vector2f Camera::m_POSITION{ 0.f, 0.f };

void Camera::Move(const Vector2f& velocity)
{
	m_POSITION += velocity;
}

void Camera::Move(float x, float y)
{
	Move(Vector2f{ x, y });
}