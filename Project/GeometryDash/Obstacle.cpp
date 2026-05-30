#include "pch.h"
#include "Obstacle.h"
#include "Texture.h"
#include "Camera.h"
#include "Player.h"
#include "Level.h"

#pragma region Init + end

Obstacle::Obstacle(const Vector2f& position, const std::string& path, int id)
	: m_Position{ new Vector2f{ position.x, position.y } }
	, m_Id{ id }
{
}

Obstacle::Obstacle(float x, float y, const std::string& path, int id)
	: Obstacle(Vector2f{ x, y }, path, id)
{

}

Obstacle::~Obstacle()
{
	delete m_Position;
}

#pragma endregion Init + end

#pragma region Getters

bool Obstacle::IsColliding(Player* player) const
{
	return utils::IsOverlapping(m_Vertices, player->GetShape());
}

Rectf Obstacle::GetRect() const
{
	const Rectf bounds
	{
		m_Position->x,
		m_Position->y,
		m_pTexture->GetWidth(),
		m_pTexture->GetHeight()
	};

	return bounds;
}

Vector2f* Obstacle::GetPosition() const
{
	return m_Position;
}

Texture* Obstacle::GetTexture() const
{
	return m_pTexture;
}

std::vector<Vector2f> Obstacle::GetVertices() const
{
	return m_Vertices;
}

int Obstacle::GetID() const
{
	return m_Id;
}

#pragma endregion Getters

#pragma region Setters

void Obstacle::SetVertices(std::vector<Vector2f>& vertices, bool updateWithPosition)
{
	if (updateWithPosition)
	{
		for (Vector2f& vertex : vertices)
		{
			vertex.x += m_Position->x;
			vertex.y += m_Position->y;
		}
	}

	m_Vertices = vertices;
}

void Obstacle::SetTexture(Texture* texture)
{
	m_pTexture = texture;
}

void Obstacle::SetPosition(const Vector2f& position)
{
	m_Position->x = position.x;
	m_Position->y = position.y;
}

#pragma endregion Setters

void Obstacle::Draw() const
{
	const Rectf drawRect
	{
		m_Position->x,
		m_Position->y,
		Level::GetCellSize(),
		Level::GetCellSize()
	};

	m_pTexture->Draw(drawRect);
}

void Obstacle::UpdateVertices()
{
	for (Vector2f& vertex : m_Vertices)
	{
		vertex += *GetPosition();
	}
}

void Obstacle::Update(float deltaTime)
{
}

void Obstacle::Reset()
{
}