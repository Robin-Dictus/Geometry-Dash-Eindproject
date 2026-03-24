#include "pch.h"
#include "Grid.h"
#include "Texture.h"
#include "Level.h"
#include <iostream>

#pragma region Init

Grid::Grid(int columns, int rows)
	: m_Columns{ columns }
	, m_Rows{ rows }
{
	for (int row{ 0 }; row < rows; ++row)
	{
		std::vector<char> rowVector{};

		for (int col{ 0 }; col < columns; ++col)
		{
			rowVector.push_back('M');
		}

		m_Grid.push_back(rowVector);
	}
}

Grid::Grid(int columns, int rows, Texture* tiles)
	: Grid(columns, rows)
{
	m_pTileTexture = tiles;
}

#pragma endregion Init

#pragma region Getters

std::vector<std::vector<char>> Grid::GetGrid()
{
	return m_Grid;
}

int Grid::GetAmountColumns() const
{
	return m_Columns;
}

int Grid::GetAmountRows() const
{
	return m_Rows;
}

char Grid::GetCell(int column, int row) const
{
	if (column < 0 || row < 0 || row >= m_Grid.size() || column >= m_Grid[0].size()) {
		return '.';
	}

	return m_Grid[row][column];
}

#pragma endregion Getters

#pragma region Setters

void Grid::SetCell(char character, int column, int row)
{
	m_Grid[row][column] = character;
}

void Grid::SetGrid(const std::vector<std::vector<char>>& grid, Texture* tiles)
{
	m_Grid = grid;
	m_Rows = m_Grid.size();
	m_Columns = m_Grid[0].size();

	m_pTileTexture = tiles;
}

#pragma endregion Setters

void Grid::Draw(const Vector2f& startPos) const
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

			if (column % 2 == 0)
			{
				srcRect.left = rectWidth;
			}

			else
			{
				srcRect.left = 0.f;
			}

			if (row % 2 == 0)
			{
				srcRect.bottom = 0.f;
			}

			else
			{
				srcRect.bottom = rectHeight;
			}

			m_pTileTexture->Draw(Rectf{ drawPosition.x, drawPosition.y, Level::GetCellSize(), Level::GetCellSize() }, srcRect, Level::GetColor());
		}
	}
}