#include "pch.h"
#include "PadManager.h"
#include "YellowPad.h"
#include "PurplePad.h"
#include "RedPad.h"
#include "BluePad.h"
#include "Texture.h"
#include "Level.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <sstream>

PadManager::PadManager(Level* pLevel)
	: m_pLevel{ pLevel }
{
	Initialize();
}

PadManager::~PadManager()
{
	DeleteTextures();
}

void PadManager::Initialize()
{
	LoadTextures();
	AddPads();
}

void PadManager::LoadTextures()
{
	m_pYellowPadText = new Texture{ "yellow pad.png" };
	m_pPurplePadText = new Texture{ "purple pad.png" };
	m_pRedPadText = new Texture{ "red pad.png" };
	m_pBluePadText = new Texture{ "blue pad.png" };
}

void PadManager::DeleteTextures()
{
	delete m_pYellowPadText;
	delete m_pPurplePadText;
	delete m_pRedPadText;
	delete m_pBluePadText;
}

void PadManager::AddPads()
{
	std::ifstream levelFile{ "level.txt" };

	if (levelFile.is_open())
	{
		std::string line{};

		while (std::getline(levelFile, line))
		{
			std::stringstream ss{ line };
			std::string padStr{};

			if (std::getline(ss, padStr, ':'))
			{
				if (padStr == "Pad")
				{
					std::string gridXStr{};
					std::string gridYStr{};

					std::string typeStr{};
					std::string flippedStr{};

					if (std::getline(ss, gridXStr, ',') && std::getline(ss, gridYStr, ',') && std::getline(ss, typeStr, ',') && std::getline(ss, flippedStr))
					{
						float gridX{ std::stof(gridXStr) };
						float gridY{ std::stof(gridYStr) };

						PadData::Type type{ static_cast<PadData::Type>(std::stoi(typeStr)) };

						bool flipped{ flippedStr == "True" };

						AddPad(gridX, gridY, type, flipped);
					}
				}
			}
		}
		levelFile.close();
	}
}

void PadManager::AddPad(float gridX, float gridY, PadData::Type type, bool flipped)
{
	const float cellSize{ Level::GetCellSize() };
	const float startX{ Level::GetStartPosition().x };
	const float startY{ Level::GetStartPosition().y };

	const Color4f colors[]
	{
		Color4f{ 1.f, 1.f, 0.f, 1.f },
		Color4f{ 1.f, 0.f, 1.f, 1.f },
		Color4f{ 0.f, 1.f, 1.f, 1.f },
		Color4f{ 1.f, 0.5f, 0.f, 1.f },
	};

	const Vector2f position
	{
		startX + gridX * cellSize,
		startY + gridY * cellSize
	};

	Pad* newPad{};

	switch (type)
	{
	case PadData::Type::Yellow:
		newPad = new YellowPad{ position, m_pLevel, m_pYellowPadText };
		break;

	case PadData::Type::Purple:
		newPad = new PurplePad{ position, m_pLevel, m_pPurplePadText };
		break;

	case PadData::Type::Blue:
		newPad = new BluePad{ position, m_pLevel, m_pBluePadText };
		break;
	case PadData::Type::Red:
		newPad = new RedPad{ position, m_pLevel, m_pRedPadText };
		break;
	}

	newPad->ChangeColor(colors[static_cast<int>(type)]);
	newPad->SetFlipped(flipped);
	newPad->CreateParticleSystem();

	m_pLevel->AddPad(newPad);
}
