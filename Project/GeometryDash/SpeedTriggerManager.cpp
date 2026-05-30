#include "pch.h"
#include "SpeedTriggerManager.h"
#include "PlayerSpeedModifier.h"
#include "NormalSpeedModifier.h"
#include "SlowSpeedModifier.h"
#include "FastSpeedModifier.h"
#include "Trigger.h"
#include "Level.h"
#include <iostream>
#include <fstream>
#include <sstream>

SpeedTriggerManager::SpeedTriggerManager(Level* pLevel)
	: m_pLevel(pLevel)
{
	AddTriggers();
}

SpeedTriggerManager::~SpeedTriggerManager()
{
	delete m_pSlowTriggerTexture;
	delete m_pNormalTriggerTexture;
	delete m_pFastTriggerTexture;
}

void SpeedTriggerManager::AddTriggers()
{
	m_pSlowTriggerTexture	=	new Texture{ "slow speed trigger.png" };
	m_pNormalTriggerTexture =	new Texture{ "default speed trigger.png" };
	m_pFastTriggerTexture	=	new Texture{ "fast speed trigger.png" };
	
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
				if (platformStr == "Speed Trigger")
				{
					AddNewTrigger(ss);
				}
			}
		}
		levelFile.close();
	}
}

void SpeedTriggerManager::AddNewTrigger(std::stringstream& ss)
{
	Player* player{ m_pLevel->GetPlayer() };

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

		const Vector2f position
		{
			Level::GetStartPosition().x + gridX * Level::GetCellSize(),
			Level::GetStartPosition().y + gridY * Level::GetCellSize()
		};

		PlayerSpeedModifier* newSpeedTrigger{};

		switch (static_cast<Player::SpeedState>(type))
		{
		case Player::SpeedState::Half:
			newSpeedTrigger = new SlowSpeedModifier{ position, player, m_pSlowTriggerTexture, rotation };
			break;

		case Player::SpeedState::Normal:
			newSpeedTrigger = new NormalSpeedModifier{ position, player, m_pNormalTriggerTexture, rotation };
			break;

		case Player::SpeedState::Double:
			newSpeedTrigger = new FastSpeedModifier{ position, player, m_pFastTriggerTexture, rotation };
			break;
		}

		m_pLevel->AddSpeedTrigger(newSpeedTrigger);
	}
}
