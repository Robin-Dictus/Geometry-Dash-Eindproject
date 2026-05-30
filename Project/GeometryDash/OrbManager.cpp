#include "pch.h"
#include "OrbManager.h"

#include "YellowOrb.h"
#include "GreenOrb.h"
#include "BlueOrb.h"
#include "RedOrb.h"
#include "PurpleOrb.h"
#include "BlackOrb.h"
#include "DashOrb.h"
#include "DashOrbGrav.h"

#include "Texture.h"
#include "Level.h"

#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>

#include "Sprite.h"

OrbManager::OrbManager(Level* pLevel)
	: m_pLevel{ pLevel }
{
	LoadTextures();
	AddOrbs();
}

OrbManager::~OrbManager()
{
	DeleteTextures();
}

void OrbManager::LoadTextures()
{
	m_pYellowOrbText	= new Texture{ "yellow orb.png" };
	m_pGreenOrbText		= new Texture{ "green orb.png" };
	m_pBlackOrbText		= new Texture{ "black orb.png" };
	m_pPurpleOrbText	= new Texture{ "purple orb.png" };
	m_pRedOrbText		= new Texture{ "red orb.png" };
	m_pBlueOrbText		= new Texture{ "blue orb.png" };
	m_pDashOrbText		= new Texture{ "dash orb.png" };
	m_pDashGravOrbText	= new Texture{ "dash orb grav.png" };

	m_pDashAnimationSprite = new Sprite{ "dash fire sheet.png", 4, 12, 1 / 15.f };
}

void OrbManager::DeleteTextures()
{
	delete m_pYellowOrbText;
	delete m_pGreenOrbText;
	delete m_pBlackOrbText;
	delete m_pPurpleOrbText;
	delete m_pRedOrbText;
	delete m_pBlueOrbText;
	delete m_pDashOrbText;
	delete m_pDashGravOrbText;

	delete m_pDashAnimationSprite;
}

void OrbManager::AddOrbs()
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
				if (platformStr == "Orb")
				{
					std::string typeStr{};

					std::string gridXStr{};
					std::string gridYStr{};

					if (std::getline(ss, gridXStr, ',') && std::getline(ss, gridYStr, ',') && std::getline(ss, typeStr))
					{
						float gridX{ std::stof(gridXStr) };
						float gridY{ std::stof(gridYStr) };

						OrbData::OrbType type{ static_cast<OrbData::OrbType>(std::stoi(typeStr)) };
						
						AddOrb(gridX, gridY, type);
					}
				}
			}
		}
		levelFile.close();
	}
}

void OrbManager::AddOrb(float gridX, float gridY, OrbData::OrbType type)
{
	const float startX{ Level::GetStartPosition().x };
	const float startY{ Level::GetStartPosition().y };

	const float cellSize{ Level::GetCellSize() };

	const Vector2f position
	{
		startX + gridX * cellSize,
		startY + gridY * cellSize
	};

	Orb* newOrb{};

	switch (type)
	{
	case OrbData::OrbType::Yellow:
		newOrb = new YellowOrb{ position, m_pYellowOrbText, m_pLevel };
		break;

	case OrbData::OrbType::Blue:
		newOrb = new BlueOrb{ position, m_pBlueOrbText, m_pLevel };
		break;

	case OrbData::OrbType::Black:
		newOrb = new BlackOrb{ position, m_pBlackOrbText, m_pLevel };
		break;

	case OrbData::OrbType::Red:
		newOrb = new RedOrb{ position, m_pRedOrbText, m_pLevel };
		break;

	case OrbData::OrbType::Purple:
		newOrb = new PurpleOrb{ position, m_pPurpleOrbText, m_pLevel };
		break;

	case OrbData::OrbType::Green:
		newOrb = new GreenOrb{ position, m_pGreenOrbText, m_pLevel };
		break;

	case OrbData::OrbType::Dash:
		newOrb = new DashOrb{ position, m_pDashOrbText, m_pLevel, m_pDashAnimationSprite };
		break;

	case OrbData::OrbType::DashGrav:
		newOrb = new DashOrbGrav{ position, m_pDashGravOrbText, m_pLevel, m_pDashAnimationSprite };
		break;
	}

	m_pLevel->AddOrb(newOrb);
}