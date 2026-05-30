#include "pch.h"
#include "ObstacleManager.h"
#include "FireBall.h"
#include "ElectricLine.h"
#include "SpinningFire.h"

#include <iostream>
#include <fstream>
#include <sstream>

ObstacleManager::ObstacleManager(Level* pLevel)
	: m_pLevel{ pLevel }
{
	AddObstacles();
}

ObstacleManager::~ObstacleManager()
{
	delete m_pSpikeTexture;

	delete m_pSpinTexture1;
	delete m_pSpinTexture2;
	delete m_pSpinTexture3;
}

void ObstacleManager::AddObstacles()
{
	m_pSpikeTexture = new Texture{ "Obstacles/spike.png" };
	
	m_pSpinTexture1 = new Texture{ "Obstacles/spinning fire 1.png" };
	m_pSpinTexture2 = new Texture{ "Obstacles/spinning fire 2.png" };
	m_pSpinTexture3 = new Texture{ "Obstacles/spinning fire 3.png" };
	
	std::ifstream levelFile{ "level.txt" };

	if (levelFile.is_open())
	{
		std::string line{};

		while (std::getline(levelFile, line))
		{
			std::stringstream ss{ line };
			std::string obstacleStr{};

			if (std::getline(ss, obstacleStr, ':'))
			{
				if (obstacleStr == "Spike")
				{
					AddSpike(ss);
				}
				
				if (obstacleStr == "Fireball")
				{
					AddFireball(ss);
				}

				if (obstacleStr == "Line Obstacle")
				{
					AddElectricLine(ss);
				}

				if (obstacleStr == "Spinning Fire")
				{
					AddSpinningFire(ss);
				}
			}
		}
		levelFile.close();
	}
}

void ObstacleManager::AddSpike(std::stringstream& ss)
{
	std::string gridXStr{};
	std::string gridYStr{};

	std::string widthStr{};
	std::string heightStr{};

	std::string flippedStr{};

	if (std::getline(ss, widthStr, ',') && std::getline(ss, heightStr, ',') && std::getline(ss, gridXStr, ',') && std::getline(ss, gridYStr, ',') && std::getline(ss, flippedStr))
	{
		const float scale{ Level::GetCellSize() / 50.f };

		float width{ std::stof(widthStr) * scale };
		float height{ std::stof(heightStr) * scale };

		float gridX{ std::stof(gridXStr) };
		float gridY{ std::stof(gridYStr) };

		bool flipped{ flippedStr == "True" };

		const Vector2f position{ m_StartPosX + gridX * m_TileSize, m_StartPosY + gridY * m_TileSize };

		Spike* newSpike{ new Spike{ position, width, height, flipped } };

		newSpike->SetTexture(m_pSpikeTexture);

		m_pLevel->AddObstacle(newSpike);
	}
}

void ObstacleManager::AddElectricLine(std::stringstream& ss)
{
	std::string gridXStr{};
	std::string gridYStr{};

	std::string gridXOtherStr{};
	std::string gridYOtherStr{};

	if (std::getline(ss, gridXStr, ',') && std::getline(ss, gridYStr, ',') && std::getline(ss, gridXOtherStr, ',') && std::getline(ss, gridYOtherStr))
	{
		const float gridX{ std::stof(gridXStr) };
		const float gridY{ std::stof(gridYStr) };
		
		const float gridXOther{ std::stof(gridXOtherStr) };
		const float gridYOther{ std::stof(gridYOtherStr) };

		const Vector2f position		{ m_StartPosX + gridX * m_TileSize, m_StartPosY + gridY * m_TileSize };
		const Vector2f positionOther{ m_StartPosX + gridXOther * m_TileSize, m_StartPosY + gridYOther * m_TileSize };

		ElectricLine* newElectricLine{ new ElectricLine{ position, positionOther } };

		m_pLevel->AddObstacle(newElectricLine);
	}
}

void ObstacleManager::AddFireball(std::stringstream& ss)
{
	std::string gridXStr{};
	std::string gridYStr{};

	std::string idStr{};
	std::string rotationStr{};

	if (std::getline(ss, gridXStr, ',') && std::getline(ss, gridYStr, ',') && std::getline(ss, idStr, ',') && std::getline(ss, rotationStr))
	{
		float gridX{ std::stof(gridXStr) };
		float gridY{ std::stof(gridYStr) };

		int id{ std::stoi(idStr) };
		float rotation{ std::stof(rotationStr) };

		const Vector2f position{ m_StartPosX + gridX * m_TileSize, m_StartPosY + gridY * m_TileSize };

		FireBall* newFireball{ new FireBall{ position, id, rotation } };

		m_pLevel->AddObstacle(newFireball);
	}
}

void ObstacleManager::AddSpinningFire(std::stringstream& ss)
{
	std::string gridXStr{};
	std::string gridYStr{};

	std::string idStr{};
	std::string spinningTypeStr{};

	if (std::getline(ss, gridXStr, ',') && std::getline(ss, gridYStr, ',') && std::getline(ss, idStr, ',') && std::getline(ss, spinningTypeStr))
	{
		float gridX{ std::stof(gridXStr) };
		float gridY{ std::stof(gridYStr) };

		int id{ std::stoi(idStr) };
		int type{ std::stoi(spinningTypeStr) };

		const Vector2f position{ m_StartPosX + gridX * m_TileSize, m_StartPosY + gridY * m_TileSize };

		SpinningFire* newSpinningFire{ new SpinningFire{ position, id, m_SpinningFirePaths[type] } };

		switch (type)
		{
		case 0:
			newSpinningFire->SetTexture(m_pSpinTexture1);
			break;

		case 1:
			newSpinningFire->SetTexture(m_pSpinTexture2);
			break;

		default:
			newSpinningFire->SetTexture(m_pSpinTexture3);
			break;

		}
		
		m_pLevel->AddObstacle(newSpinningFire);
	}
}