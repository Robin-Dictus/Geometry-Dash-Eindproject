#include "pch.h"
#include "Grid.h"
#include "Texture.h"
#include "Level.h"
#include "Camera.h"
#include <iostream>

#pragma region Init

Grid::Grid(int columns, int rows)
	: m_Columns{ columns }
	, m_Rows{ rows }
{
}

Grid::Grid(int columns, int rows, Texture* tiles)
	: Grid(columns, rows)
{
	m_pTileTexture = tiles;
	m_pSideTexture = nullptr;
}

Grid::Grid(int columns, int rows, Texture* tiles, Texture* sides)
	: Grid(columns, rows)
{
	m_pSideTexture = sides;
	m_pTileTexture = tiles;
}

#pragma endregion Init

#pragma region Getters

int Grid::GetAmountColumns() const
{
	return m_Columns;
}

int Grid::GetAmountRows() const
{
	return m_Rows;
}

#pragma endregion Getters

#pragma region Setters

void Grid::SetTextureTiles(Texture* tiles)
{
	m_pTileTexture = tiles;
}

void Grid::SetTextureSides(Texture* sides)
{
	delete m_pSideTexture;
	m_pSideTexture = sides;
}

#pragma endregion Setters

void Grid::Draw(const Vector2f& startPos, const Color4f& color) const
{
	DrawTiles(startPos, color);

	if (m_pSideTexture != nullptr)
	{
		DrawSides(startPos, color);
	}
}


void Grid::DrawTiles(const Vector2f& startPos, const Color4f& color) const
{
	Vector2f drawPosition{};

	const float rectWidth{ m_pTileTexture->GetWidth() / 2 };
	const float rectHeight{ m_pTileTexture->GetHeight() / 2 };

	Rectf srcRect
	{
		0.f,
		rectHeight,
		rectWidth,
		rectHeight
	};

	for (int column{ 0 }; column < m_Columns; ++column)
	{
		for (int row{ 0 }; row < m_Rows; ++row)
		{
			drawPosition.x = startPos.x + Level::GetCellSize() * column;
			drawPosition.y = startPos.y + Level::GetCellSize() * row;

			const int xPosInt{ static_cast<int>(startPos.x / Level::GetCellSize()) + column };
			const int yPosInt{ static_cast<int>(startPos.y / Level::GetCellSize()) + row };

			srcRect.left = 0.f;
			srcRect.bottom = 0.f;

			if (xPosInt % 2 == 0)
			{
				srcRect.left = rectWidth;
			}

			if (yPosInt % 2 == 0)
			{
				srcRect.bottom = rectHeight;
			}

			const Rectf drawRect
			{
				drawPosition.x,
				drawPosition.y,
				Level::GetCellSize(),
				Level::GetCellSize()
			};

			if (IsOnScreen(drawRect))
			{
				m_pTileTexture->Draw(drawRect, srcRect, color);
			}
		}
	}
}

void Grid::DrawSides(const Vector2f& startPos, const Color4f& color) const
{
	Vector2f drawPosition{};

	const float rectWidth{ m_pSideTexture->GetWidth() / 2 };
	const float rectHeight{ m_pSideTexture->GetHeight() / 2 };

	const float aspectRatio{ rectWidth / rectHeight };

	Rectf srcRect
	{
		0.f,
		rectHeight,
		rectWidth,
		rectHeight
	};

	for (int column{ -1 }; column < 1; ++column)
	{
		for (int row{ 0 }; row < m_Rows; ++row)
		{
			const int yPosInt{ static_cast<int>(std::ceilf(startPos.y) + row) };

			drawPosition.x = startPos.x + Level::GetCellSize() * m_Columns;

			if (column == -1)
			{
				drawPosition.x = startPos.x - Level::GetCellSize() * aspectRatio;
			}

			drawPosition.y = startPos.y + Level::GetCellSize() * row;

			srcRect.left = (column == -1 ? 0.f : rectWidth);
			srcRect.bottom = (yPosInt % 2 == 0 ? rectHeight : 0.f);

			const Rectf drawRect
			{
				drawPosition.x,
				drawPosition.y,
				Level::GetCellSize() * aspectRatio,
				Level::GetCellSize()
			};

			if (IsOnScreen(drawRect))
			{
				m_pSideTexture->Draw(drawRect, srcRect, color);
			}
		}
	}
}

bool Grid::IsOnScreen(const Rectf& sprite) const
{
	const Rectf viewport
	{
		Camera::m_DrawPosition.x,
		Camera::m_DrawPosition.y,
		Camera::GetScreenWidth(),
		Camera::GetScreenHeight()
	};

	return utils::IsOverlapping(viewport, sprite);
}
