#pragma once
#include <vector>
#include "Grid.h"
#include "Vector2f.h"

class Level;
class Player;
class ForegroundColor;

class Platform final
{
public:
	explicit Platform(Grid* grid);
	explicit Platform(Grid* grid, const Vector2f& position);
	explicit Platform(int columns, int rows, const Vector2f& position);
	explicit Platform(int columns, int rows, const Vector2f& position, Texture* tiles, bool isObstacle, ForegroundColor* color, int id = 0);
	explicit Platform(const Platform&) = default;
	explicit Platform(Platform&&) = default;
	
	Platform& operator=(const Platform&) = delete;
	Platform& operator=(Platform&&) = delete;
	
	~Platform();

	Grid* GetGrid() const;
	Vector2f GetPosition() const;
	Vector2f* GetPositionPtr();
	Rectf GetRect() const;
	int GetID() const;
	bool IsObstacle() const;
	
	void SetPosition(Vector2f& position);
	void CreateRect();
	void SetActive(bool active);
	
	void Draw() const;
	void Update();

	void Reset();

	Vector2f DetectPlayerCollision(Level* level);

private:
	Grid* m_pGrid;
	Vector2f* m_Position{};
	Vector2f m_StartPosition{};
	ForegroundColor* m_FgColor;
	
	std::vector<Vector2f> m_Vertices{};

	Rectf m_Rect{};

	int m_Id{};

	float m_OffsetToCamX{};
	float m_OffsetToCamY{};

	bool m_IsObstacle{};

	bool m_IsActive{ true };
	
	bool DetectPlayerSideCollision(Level* level, Player* player);
	
	bool DetectPlayerVerticalCollision(Player* player, int direction, float& outCollisionY);

	bool DetectPlayerDownCollision(Player* player, float& collision);
	bool DetectPlayerUpCollision(Player* player, float& collision);
};