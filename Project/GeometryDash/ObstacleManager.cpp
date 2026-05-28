#include "pch.h"
#include "ObstacleManager.h"
#include "FireBall.h"
#include "ElectricLine.h"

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
}

void ObstacleManager::AddObstacles()
{
	m_pSpikeTexture = new Texture{ "Obstacles/spike.png" };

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
		float width{ std::stof(widthStr) };
		float height{ std::stof(heightStr) };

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