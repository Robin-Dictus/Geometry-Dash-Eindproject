#include "pch.h"
#include "ForegroundManager.h"
#include "ForegroundColor.h"
#include "Level.h"

#include <iostream>
#include <fstream>
#include <sstream>

ForegroundManager::ForegroundManager(Level* pLevel)
	: m_pLevel{ pLevel }
{
	AddColors();
}

void ForegroundManager::AddColors()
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
				if (platformStr == "Fg Color")
				{
					LoadNewFgColor(ss);
				}
			}
		}
	}
}

void ForegroundManager::LoadNewFgColor(std::stringstream& ss)
{
	std::string redStr{};
	std::string greenStr{};
	std::string blueStr{};

	std::string idStr{};
	
	if (std::getline(ss, redStr, ',') && std::getline(ss, greenStr, ',') && std::getline(ss, blueStr, ',') && std::getline(ss, idStr))
	{
		const float red{ std::stof(redStr) };
		const float green{ std::stof(greenStr) };
		const float blue{ std::stof(blueStr) };

		const int id{ std::stoi(idStr) };

		AddNewFgColor(Color4f{ red, green, blue, 1.f }, id);
	}
}


void ForegroundManager::AddNewFgColor(const Color4f& color, int id)
{
	ForegroundColor* newColor{ new ForegroundColor{ color, id } };

	m_pLevel->AddForegroundColor(newColor);
}