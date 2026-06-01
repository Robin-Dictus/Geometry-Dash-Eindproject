#pragma once
#include "Spike.h"
#include "Level.h"
#include "Texture.h"

class ObstacleManager final
{
public:
	explicit ObstacleManager(Level* pLevel);
	explicit ObstacleManager(const ObstacleManager&) = default;
	explicit ObstacleManager(ObstacleManager&&) = default;

	ObstacleManager& operator=(const ObstacleManager&) = delete;
	ObstacleManager& operator=(ObstacleManager&&) = delete;

	~ObstacleManager();

private:
	Level* m_pLevel;
	Texture* m_pSpikeTexture{};

	Texture* m_pSpinTexture1{};
	Texture* m_pSpinTexture2{};
	Texture* m_pSpinTexture3{};
	
	const float m_StartPosX{ Level::GetStartPosition().x };
	const float m_StartPosY{ Level::GetStartPosition().y };

	const float m_TileSize{ Level::GetCellSize() };

	std::vector<std::string> m_SpinningFirePaths
	{
		"spinning fire 1.svg",
		"spinning fire 2.svg",
		"spinning fire 3.svg",
	};

	void AddObstacles();

	void AddSpike(std::stringstream& ss);
	void AddElectricLine(std::stringstream& ss);
	void AddFireball(std::stringstream& ss);
	void AddSpinningFire(std::stringstream& ss);
};