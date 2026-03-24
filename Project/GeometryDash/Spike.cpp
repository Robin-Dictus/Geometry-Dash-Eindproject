#include "pch.h"
#include "Spike.h"
#include "Camera.h"

Spike::Spike(const Vector2f& position)
	:
	Obstacle(position, "Obstacles/spike.png")
{
	UpdateVertices();
}

void Spike::UpdateVertices()
{
	std::vector<Vector2f> vertices
	{
		Vector2f{ 0.f, 0.f },
		Vector2f{ m_Width / 2, m_Height },
		Vector2f{ m_Width, 0.f },
	};

	SetVertices(vertices);
}

void Spike::Update(float deltaTime)
{
	Obstacle::Update(deltaTime);

	UpdateVertices();
}