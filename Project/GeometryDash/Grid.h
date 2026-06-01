#pragma once
#include <vector>
#include "Vector2f.h"

class Texture;

class Grid final
{
public:
	explicit Grid(int columns, int rows);
	explicit Grid(int columns, int rows, Texture* tiles);
	explicit Grid(int columns, int rows, Texture* tiles, Texture* sides);
	
	int GetAmountColumns() const;
	int GetAmountRows() const;
	
	void SetTextureTiles(Texture* tiles);
	void SetTextureSides(Texture* sides);
	
	void Draw(const Vector2f& startPos, const Color4f& color) const;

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

	Texture* m_pSideTexture{};
	Texture* m_pTileTexture{};

	void DrawTiles(const Vector2f& startPos, const Color4f& color) const;
	void DrawSides(const Vector2f& startPos, const Color4f& color) const;

	bool IsOnScreen(const Rectf& sprite) const;
};

