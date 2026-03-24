#pragma once
#include <vector>
#include "Vector2f.h"

class Texture;

class Grid final
{
public:
	Grid(int columns, int rows);
	Grid(int columns, int rows, Texture* tiles);
	
	std::vector<std::vector<char>> GetGrid();
	int GetAmountColumns() const;
	int GetAmountRows() const;
	char GetCell(int column, int row) const;

	void SetGrid(const std::vector<std::vector<char>>& grid, Texture* tiles);
	void SetCell(char character, int column, int row);

	void Draw(const Vector2f& startPos) const;

private:
	enum class Tiles
	{
		Middle,
		Top,
		Bottom,
		Left,
		Right
	};

	int m_Columns{};
	int m_Rows{};

	Texture* m_pTileTexture{};

	std::vector<std::vector<char>> m_Grid{};
};

