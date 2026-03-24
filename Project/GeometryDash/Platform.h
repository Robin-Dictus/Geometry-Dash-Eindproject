#pragma once
#include <vector>
#include "Grid.h"
#include "Vector2f.h"

class Level;
class Player;

class Platform
{
public:
	Platform(Grid* grid);
	Platform(Grid* grid, const Vector2f& position);
	Platform(int columns, int rows, const Vector2f& position);
	Platform(int columns, int rows, const Vector2f& position, Texture* tiles);
	~Platform();

	Grid* GetGrid() const;
	Vector2f GetPosition() const;
	
	void SetPosition(const Vector2f& position);
	void CreateRect();
	void SetActive(bool active);
	
	void Draw() const;
	void Update(Level* level);

	Vector2f DetectPlayerCollision(Level* level);

private:
	Grid* m_pGrid;
	Vector2f m_Position{};
	
	Rectf m_Rect{};

	float m_OffsetToCamX{};
	float m_OffsetToCamY{};

	bool m_IsActive{ true };
	
	int FindSmallestIndex(const std::vector<int>& array);
	
	bool DetectPlayerUpCollision(Player* player);
	
	bool DetectPlayerVerticalCollision(Player* player, int direction);

	bool DetectPlayerDownCollision(Player* player);
	bool DetectPlayerSideCollision(Level* level, Player* player);
};