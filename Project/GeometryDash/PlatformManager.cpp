#include "pch.h"
#include "PlatformManager.h"
#include "SVGParser.h"
#include "WavePlatform.h"
#include "ForegroundColor.h"
#include "Camera.h"
#include <iostream>
#include <fstream>
#include <sstream>

PlatformManager::PlatformManager(Level* pLevel)
	: m_pLevel(pLevel)
{
	AddPlatforms();

	AddWavePlatforms();
}

PlatformManager::~PlatformManager()
{
	for (Texture* texture : m_TileTextures)
	{
		delete texture;
	}

	delete m_pFloorTexture;
	delete m_pSideTexture1;

	m_pFloorTexture = nullptr;

}

void PlatformManager::AddPlatforms()
{
	m_pTileTexture1 = new Texture{ "platform tiles 1.png" };
	m_pTileTexture2 = new Texture{ "platform tiles 2.png" };
	m_pTileTexture3 = new Texture{ "platform tiles 3.png" };
	
	m_pLavaTileTexture = new Texture{ "lava tiles.png" };

	m_pSideTexture1 = new Texture{ "tile platform 1 sides.png" };
	
	m_TileTextures.push_back(m_pTileTexture1);
	m_TileTextures.push_back(m_pTileTexture2);
	m_TileTextures.push_back(m_pTileTexture3);
	m_TileTextures.push_back(m_pLavaTileTexture);

	m_pFloorTexture = new Texture{ "floor.png" };

	std::ifstream levelFile{ "level.txt" };

	if (levelFile.is_open())
	{
		std::string line{};

		while (std::getline(levelFile, line))
		{
			std::stringstream ss{ line };
			std::string platformStr{};
			
			if (std::getline(ss, platformStr, ':'))
			{
				if (platformStr == "Platform")
				{
					AddNewPlatform(ss);
				}
			}
		}
		levelFile.close();
	}

	const int floorRows{ 4 };

	Vector2f floorPosition{ 0.f, -(floorRows) / 2 * Level::GetCellSize() };

	Platform* m_pFloorPlatform{ new Platform{ 1000, floorRows, floorPosition, m_pFloorTexture, false, GetForegroundFromId(0) } };

	m_pLevel->AddPlatform(m_pFloorPlatform);
}

void PlatformManager::AddNewPlatform(std::stringstream& ss)
{
	std::string sizeXStr{};
	std::string sizeYStr{};

	std::string gridXStr{};
	std::string gridYStr{};

	std::string isObstacleStr{};
	std::string textureTypeStr{};

	std::string idStr{};
	
	if (std::getline(ss, sizeXStr, ',') && std::getline(ss, sizeYStr, ',')
		&& std::getline(ss, gridXStr, ',') && std::getline(ss, gridYStr, ',')
		&& std::getline(ss, isObstacleStr, ',') && std::getline(ss, textureTypeStr, ',')
		&& std::getline(ss, idStr))
	{
		int sizeX{ std::stoi(sizeXStr) };
		int sizeY{ std::stoi(sizeYStr) };

		float gridX{ std::stof(gridXStr) };
		float gridY{ std::stof(gridYStr) };

		bool isObstacle{ isObstacleStr[0] == 'T' }; // first character is T from "True"
		int textureType{ std::stoi(textureTypeStr) };

		int id{ std::stoi(idStr) };
		
		Vector2f position
		{
			Level::GetStartPosition().x + gridX * Level::GetCellSize(),
			Level::GetStartPosition().y + gridY * Level::GetCellSize()
		};

		Platform* newPlat{ new Platform{sizeX, sizeY, position, m_TileTextures[textureType], isObstacle, GetForegroundFromId(textureType), id } };

		if (textureType < 2)
		{
			newPlat->GetGrid()->SetTextureSides(m_pSideTexture1);
		}

		else
		{
			newPlat->GetGrid()->SetTextureSides(nullptr);
		}

		m_pLevel->AddPlatform(newPlat);
	}
}

void PlatformManager::AddWavePlatforms()
{
	std::vector<std::vector<Vector2f>> vertices{};
	std::vector<std::vector<Vector2f>> vertices2{};

	SVGParser::GetVerticesFromSvgFile("wave platform 1.svg", vertices);
	SVGParser::GetVerticesFromSvgFile("wave platform 2.svg", vertices2);

	const Vector2f position{ 632.f, 0.f };
	
	m_pWavePlatformTexture1 = new Texture{ "wave platform 1.png" };
	m_pWavePlatformTexture2 = new Texture{ "wave platform 2.png" };

	WavePlatform* newWavePlatform{ new WavePlatform{ position, vertices, m_pWavePlatformTexture1, GetForegroundFromId(0) }};
	m_pLevel->AddWavePlatform(newWavePlatform);

	const Vector2f position2{ 786.f, 0.f };

	WavePlatform* newWavePlatform2{ new WavePlatform{ position2, vertices2, m_pWavePlatformTexture2, GetForegroundFromId(0) } };
	m_pLevel->AddWavePlatform(newWavePlatform2);
}


ForegroundColor* PlatformManager::GetForegroundFromId(int id) const
{
	std::vector<ForegroundColor*> foregrounds{ m_pLevel->GetForegrounds() };

	int low{ 0 };
	int high{ static_cast<int>(foregrounds.size()) - 1 };
	int mid{};

	while (low <= high)
	{
		mid = low + (high - low) / 2;

		if (foregrounds[mid]->GetId() == id)
		{
			break;
		}

		if (foregrounds[mid]->GetId() < id)
		{
			low = mid + 1;
		}

		else
		{
			high = mid - 1;
		}
	}

	return foregrounds[mid];
}
