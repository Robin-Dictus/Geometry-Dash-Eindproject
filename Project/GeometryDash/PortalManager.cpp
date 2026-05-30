#include "pch.h"
#include "PortalManager.h"
#include "NormalGravityPortal.h"
#include "UpsideDownPortal.h"
#include "Teleportal.h"
#include "MiniPortal.h"
#include "NormalSizePortal.h"
#include "CubePortal.h"
#include "ShipPortal.h"
#include "WavePortal.h"
#include "RobotPortal.h"
#include "UfoPortal.h"
#include "SpiderPortal.h"
#include "Texture.h"
#include "Level.h"

#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>

PortalManager::PortalManager(Level* pLevel)
	: m_pLevel{ pLevel }
{
	LoadTextures();
	AddPortals();
}

PortalManager::~PortalManager()
{
	DeleteTextures();
}

void PortalManager::LoadTextures()
{
	m_pNormalGravityPortalTexture = new Texture{ "normal gravity portal.png" };
	m_pUpsideDownPortalTexture = new Texture{ "upside down portal.png" };
	m_pTeleportalTexture = new Texture{ "teleportal.png" };

	m_pMiniPortalTexture = new Texture{ "mini portal.png" };
	m_pNormalSizePortalTexture = new Texture{ "grow portal.png" };
	m_pCubePortalTexture = new Texture{ "cube portal.png" };
	m_pShipPortalTexture = new Texture{ "ship portal.png" };
	m_pWavePortalTexture = new Texture{ "wave portal.png" };
	m_pRobotPortalTexture = new Texture{ "robot portal.png" };
	m_pUfoPortalTexture = new Texture{ "ufo portal.png" };
	m_pSpiderPortalTexture = new Texture{ "spider portal.png" };
}

void PortalManager::DeleteTextures()
{
	delete m_pNormalGravityPortalTexture;
	delete m_pUpsideDownPortalTexture;
	delete m_pTeleportalTexture;
	delete m_pMiniPortalTexture;
	delete m_pNormalSizePortalTexture;
	delete m_pCubePortalTexture;
	delete m_pShipPortalTexture;
	delete m_pWavePortalTexture;
	delete m_pRobotPortalTexture;
	delete m_pUfoPortalTexture;
	delete m_pSpiderPortalTexture;
}

void PortalManager::AddPortals()
{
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
				if (platformStr == "Portal")
				{
					LoadNewPortal(ss);
				}
			}
		}
		levelFile.close();
	}

	Player* pPlayer{ m_pLevel->GetPlayer() };

	// hardcoded want was moeilijk om toe te voegen in level editor toen
	const std::vector<PortalData> portals
	{
		//			gridX,	gridY,	rot,			type,					gridX2,		gridY2, rot 2
		PortalData{ 206.f,	4.75f,	0.f, PortalData::Type::Teleportal,		205.9f,		10.6f,	180.f },
		PortalData{ 215.5f,	8.5f,	-90.f, PortalData::Type::Teleportal,	215.5f,		15.5f,	90.f },
	};

	const float cellSize{ Level::GetCellSize() };
	const float startX{ Level::GetStartPosition().x };
	const float startY{ Level::GetStartPosition().y };

	for (int index{ 0 }; index < portals.size(); ++index)
	{
		PortalData data{ portals[index] };

		Teleportal* newPortal{ new Teleportal{ Vector2f{ startX + data.gridX * cellSize, startY + data.gridY * cellSize}, Vector2f{ startX + data.gridXSecond * cellSize, startY + data.gridYSecond * cellSize}, pPlayer, m_pTeleportalTexture, data.rotation, data.rotationSecond} };

		m_pLevel->AddPortal(newPortal);
	}
}

void PortalManager::LoadNewPortal(std::stringstream& ss)
{
	Player* pPlayer{ m_pLevel->GetPlayer() };

	std::string gridXStr{};
	std::string gridYStr{};

	std::string rotationStr{};
	std::string typeStr{};

	if (std::getline(ss, gridXStr, ',') && std::getline(ss, gridYStr, ',') && std::getline(ss, rotationStr, ',') && std::getline(ss, typeStr))
	{
		float gridX{ std::stof(gridXStr) };
		float gridY{ std::stof(gridYStr) };

		float rotation{ std::stof(rotationStr) };
		int type{ std::stoi(typeStr) };

		const float cellSize{ Level::GetCellSize() };
		const float startX{ Level::GetStartPosition().x };
		const float startY{ Level::GetStartPosition().y };

		const Vector2f position
		{
			startX + gridX * cellSize,
			startY + gridY * cellSize
		};

		AddNewPortal(position, rotation, type, pPlayer);
	}
}

void PortalManager::AddNewPortal(const Vector2f& position, float rotation, int type, Player* pPlayer)
{
	Portal* newPortal{};

	switch (static_cast<PortalData::Type>(type))
	{
	case PortalData::Type::NormalGravity:
		newPortal = new NormalGravityPortal{ position, pPlayer, m_pNormalGravityPortalTexture, rotation };
		break;

	case PortalData::Type::UpsideDownGravity:
		newPortal = new UpsideDownPortal{ position, pPlayer, m_pUpsideDownPortalTexture, rotation };
		break;

	case PortalData::Type::Shrink:
		newPortal = new MiniPortal{ position, pPlayer, m_pMiniPortalTexture, rotation };
		break;

	case PortalData::Type::Grow:
		newPortal = new NormalSizePortal{ position, pPlayer, m_pNormalSizePortalTexture, rotation };
		break;

	case PortalData::Type::Cube:
		newPortal = new CubePortal{ position, pPlayer, m_pCubePortalTexture, rotation };
		break;

	case PortalData::Type::Ship:
		newPortal = new ShipPortal{ position, pPlayer, m_pShipPortalTexture, rotation };
		break;

	case PortalData::Type::Wave:
		newPortal = new WavePortal{ position, pPlayer, m_pWavePortalTexture, rotation };
		break;

	case PortalData::Type::Robot:
		newPortal = new RobotPortal{ position, pPlayer, m_pRobotPortalTexture, rotation };
		break;

	case PortalData::Type::Ufo:
		newPortal = new UfoPortal{ position, pPlayer, m_pUfoPortalTexture, rotation };
		break;

	case PortalData::Type::Spider:
		newPortal = new SpiderPortal{ position, pPlayer, m_pSpiderPortalTexture, rotation };
		break;
	}

	m_pLevel->AddPortal(newPortal);
}