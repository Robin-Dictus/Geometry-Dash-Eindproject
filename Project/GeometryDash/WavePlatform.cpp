#include "pch.h"
#include "WavePlatform.h"
#include "ForegroundColor.h"
#include "utils.h"
#include "Level.h"

WavePlatform::WavePlatform(const Vector2f& position, const std::vector<std::vector<Vector2f>>& vertices, Texture* pTexture, ForegroundColor* pForegroundColor)
	: m_Position{ position }
	, m_Vertices{ vertices }
	, m_pTexture{ pTexture }
	, m_pForegroundColor{ pForegroundColor }
{
	const float cellSize{ Level::GetCellSize() };

	for (std::vector<Vector2f>& vertices : m_Vertices)
	{
		for (Vector2f& vertex : vertices)
		{
			vertex.x += 200.f + position.x * cellSize;

			vertex.y += 100.f + position.y * cellSize;

			if (vertex.y < m_LowestY)
			{
				m_LowestY = vertex.y;
			}

			if (vertex.y > m_HighestY)
			{
				m_HighestY = vertex.y;
			}
		}
	}
}

WavePlatform::~WavePlatform()
{
	delete m_pTexture;
}

std::vector<std::vector<Vector2f>> WavePlatform::GetVertices() const
{
	return m_Vertices;
}

void WavePlatform::Draw() const
{
	glPushMatrix();
	{
		const Vector2f drawPos
		{
			200.f + m_Position.x * Level::GetCellSize(),
			100.f + m_Position.y * Level::GetCellSize(),
		};

		m_pTexture->Draw(drawPos, {}, m_pForegroundColor->GetDrawColor());
	}
	glPopMatrix();

	//for (const std::vector<Vector2f>& vertices : m_Vertices)
	//{
	//	utils::DrawPolygon(vertices);
	//}
}