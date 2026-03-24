#include "pch.h"
#include "Obstacle.h"
#include "Texture.h"
#include "Camera.h"
#include "Player.h"
#include "Level.h"

#pragma region Init + end

Obstacle::Obstacle(const Vector2f& position, const std::string& path)
	:
	m_Position{ position }
{
	m_OffsetToCamX = m_Position.x - Camera::m_POSITION.x;
	m_OffsetToCamY = m_Position.y - Camera::m_POSITION.y;
}

Obstacle::Obstacle(float x, float y, const std::string& path)
	:
	Obstacle(Vector2f{ x, y }, path)
{

}

Obstacle::~Obstacle()
{
}

#pragma endregion Init + end

#pragma region Getters

bool Obstacle::IsColliding(Player* player) const
{
	return utils::IsOverlapping(m_Vertices, player->GetShape());
}

Vector2f Obstacle::GetPosition() const
{
	return m_Position;
}

#pragma endregion Getters

#pragma region Setters

void Obstacle::SetVertices(std::vector<Vector2f>& vertices)
{
	for (Vector2f& vertex : vertices)
	{
		vertex.x += m_Position.x;
		vertex.y += m_Position.y;
	}

	m_Vertices = vertices;
}

void Obstacle::SetTexture(Texture* texture)
{
	m_pTexture = texture;
}

void Obstacle::SetPosition(const Vector2f& position)
{
	m_Position = position;
}

#pragma endregion Setters

void Obstacle::Draw() const
{
	const Rectf drawRect
	{
		m_Position.x,
		m_Position.y,
		Level::GetCellSize(),
		Level::GetCellSize()
	};

	utils::DrawPolygon(m_Vertices);

	m_pTexture->Draw(drawRect, {}, Level::GetColor());
}

void Obstacle::Update(float deltaTime)
{
	m_Position.x = Camera::m_POSITION.x + m_OffsetToCamX;
	m_Position.y = Camera::m_POSITION.y + m_OffsetToCamY;
}