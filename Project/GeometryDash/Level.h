#pragma once
#include "Vector2f.h"
#include "Player.h"
#include "Obstacle.h"
#include "Platform.h"
#include "Orb.h"
#include "Texture.h"
#include <vector>

class Pad;

class Level final
{
public:
	Level(Player* player);
	~Level();
	
	Vector2f GetStartPos() const;

	void AddObstacle(Obstacle* obstacle);
	void AddOrb(Orb* orb);
	void AddPlatform(Platform* platform);
	void AddPad(Pad* pad);

	static void SetColor(const Color4f& color);
	void SetColor(float r, float g, float b);
	void SetWidthHeight(float width, float height);
	void Reset();
	static void SetCellSize(float windowHeight);

	static float GetCellSize();
	static Color4f GetColor();
	Player* GetPlayer();

	void Update(float deltaTime);
	void Draw() const;

private:
	Player* m_pPlayer;
	Vector2f m_PlayerStartPosition{};

	const float m_MinCollisionDist{ 50.f };

	std::vector<Obstacle*> m_pObstacleVector{};
	std::vector<Orb*> m_pOrbVector{};
	std::vector<Pad*> m_pPadVector{};
	std::vector<Platform*> m_pPlatformVector{};

	static Color4f m_CurrentColor;

	float m_WindowWidth{};
	float m_WindowHeight{};

	static float m_GridCellSize;

	void UpdateObstacles(float deltaTime);
	void UpdateOrbs(float deltaTime);
	void UpdatePlatforms(float deltaTime);
	void UpdatePads();

	void DrawBackground() const;
	void DrawObstacles() const;
	void DrawOrbs() const;
	void DrawPlatforms() const;
	void DrawPads() const;

};

