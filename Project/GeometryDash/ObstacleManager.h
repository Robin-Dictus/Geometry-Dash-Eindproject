#pragma once
#include "Spike.h"
#include "Level.h"
#include "Texture.h"

struct SpikeData
{
	float gridX;
	float gridY;
};

class ObstacleManager
{
public:
	explicit ObstacleManager(Level* pLevel);
	~ObstacleManager();

private:
	Level* m_pLevel;
	Texture* m_pSpikeTexture{};

	const float m_StartPosX{ 200.f };
	const float m_StartPosY{ 100.f };

	const float m_TileSize{ 50.f };

	void AddObstacles();

	void AddSpike(std::stringstream& ss);
	void AddElectricLine(std::stringstream& ss);
	void AddFireball(std::stringstream& ss);
};