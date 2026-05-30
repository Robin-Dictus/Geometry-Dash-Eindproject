#include "pch.h"
#include "Spike.h"
#include "Camera.h"
#include "Texture.h"

Spike::Spike(const Vector2f& position, float width, float height, bool flipped)
	: Obstacle(position, "Obstacles/spike.png")
{
	m_Width = width;
	m_Height = height;
	m_Flipped = flipped;
	UpdateVertices();
}

void Spike::UpdateVertices()
{
	std::vector<Vector2f> vertices
	{
		Vector2f{ 0.f, m_Height * m_Flipped},
		Vector2f{ m_Width / 2, m_Height * !m_Flipped },
		Vector2f{ m_Width, m_Height * m_Flipped },
	};

	SetVertices(vertices, true);
}

void Spike::Update(float deltaTime)
{
	Obstacle::Update(deltaTime);

	UpdateVertices();
}

void Spike::Draw() const
{
	glPushMatrix();
	{
		utils::SetColor(Color4f{ 1.f, 1.f, 1.f, 1.f });
		utils::FillPolygon(GetVertices());
	}
	glPopMatrix();
}