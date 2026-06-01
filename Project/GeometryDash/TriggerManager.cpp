#include "pch.h"
#include "TriggerManager.h"
#include "Level.h"
#include "BackgroundColorTrigger.h"
#include "ForegroundColorTrigger.h"
#include "ForegroundColor.h"
#include "FgPulseColorTrigger.h"
#include "BgPulseColorTrigger.h"
#include "MoveObjectTrigger.h"
#include "RotateTrigger.h"
#include "ShakeCameraTrigger.h"
#include "FinishTrigger.h"

#include "SpinningFire.h"

#include "Obstacle.h"
#include "Camera.h"

#include <iostream>
#include <fstream>
#include <sstream>

TriggerManager::TriggerManager(Level* pLevel, Background* pBackground, Camera* pCamera)
	: m_pLevel{ pLevel }
	, m_pBackground{ pBackground }
	, m_pCamera{ pCamera }
{
	AddTriggers();
}

void TriggerManager::LoadNewBgTrigger(std::stringstream& ss)
{
	std::string gridXStr{};
	
	std::string redStr{};
	std::string greenStr{};
	std::string blueStr{};

	std::string durationStr{};

	if (std::getline(ss, gridXStr, ',') && std::getline(ss, redStr, ',') && std::getline(ss, greenStr, ',') && std::getline(ss, blueStr, ',') && std::getline(ss, durationStr))
	{
		float gridX{ std::stof(gridXStr) };
		
		float red{ std::stof(redStr) };
		float green{ std::stof(greenStr) };
		float blue{ std::stof(blueStr) };

		float duration{ std::stof(durationStr) };
		
		const float cellSize{ Level::GetCellSize() };
		
		const float positionX{ m_StartX + (gridX + 0.5f) * cellSize };

		const Color4f transColor{ red, green, blue, 1.f };

		AddNewBgTrigger(positionX, duration, transColor);
	}
}

void TriggerManager::AddNewBgTrigger(float xPosition, float duration, const Color4f& transColor)
{
	BackgroundColorTrigger* newTrigger{ new BackgroundColorTrigger{ xPosition, m_pLevel->GetPlayer(), m_pBackground, duration, transColor } };

	m_pLevel->AddTrigger(newTrigger);
}

void TriggerManager::LoadNewFgTrigger(std::stringstream& ss)
{
	std::string gridXStr{};
	
	std::string redStr{};
	std::string greenStr{};
	std::string blueStr{};

	std::string durationStr{};
	std::string idStr{};

	if (
		std::getline(ss, gridXStr, ',') && std::getline(ss, redStr, ',') 
		&& std::getline(ss, greenStr, ',') && std::getline(ss, blueStr, ',') 
		&& std::getline(ss, durationStr, ',') && std::getline(ss, idStr))
	{
		float gridX{ std::stof(gridXStr) };
		
		float red{ std::stof(redStr) };
		float green{ std::stof(greenStr) };
		float blue{ std::stof(blueStr) };

		float duration{ std::stof(durationStr) };
		int id{ std::stoi(idStr) };
		
		const float cellSize{ Level::GetCellSize() };
		
		const float positionX{ m_StartX + (gridX + 0.5f) * cellSize };

		const Color4f transColor{ red, green, blue, 1.f };

		AddNewFgTrigger(positionX, duration, transColor, id);
	}
}

void TriggerManager::AddNewFgTrigger(float xPosition, float duration, const Color4f& transColor, int id)
{
	ForegroundColorTrigger* newTrigger{ new ForegroundColorTrigger{ xPosition, m_pLevel->GetPlayer(), duration, transColor, GetForegroundFromId(id) } };

	m_pLevel->AddTrigger(newTrigger);
}

void TriggerManager::LoadNewShakeTrigger(std::stringstream& ss)
{
	std::string gridXStr{};

	std::string amplitudeStr{};
	std::string durationStr{};
	
	if (std::getline(ss, gridXStr, ',') && std::getline(ss, amplitudeStr, ',') && std::getline(ss, durationStr))
	{
		float gridX{ std::stof(gridXStr) };

		float amplitude{ std::stof(amplitudeStr) };
		float duration{ std::stof(durationStr) };

		const float cellSize{ Level::GetCellSize() };
		
		const float positionX{ m_StartX + (gridX + 0.5f) * cellSize };

		AddNewShakeTrigger(positionX, amplitude * 2.f, duration);
	}
}

void TriggerManager::AddNewShakeTrigger(float xPosition, float amplitude, float duration)
{
	ShakeCameraTrigger* newTrigger{ new ShakeCameraTrigger{ xPosition, m_pLevel->GetPlayer(), m_pCamera, amplitude, duration } };

	m_pLevel->AddTrigger(newTrigger);
}

void TriggerManager::AddTriggers()
{
	std::ifstream levelFile{ "level.txt" };

	if (levelFile.is_open())
	{
		std::string line{};

		while (std::getline(levelFile, line))
		{
			std::stringstream ss{ line };
			std::string triggerStr{};

			if (std::getline(ss, triggerStr, ':'))
			{
				if (triggerStr == "Bg Trigger")
				{
					LoadNewBgTrigger(ss);
				}

				if (triggerStr == "Fg Trigger")
				{
					LoadNewFgTrigger(ss);
				}

				if (triggerStr == "Move Trigger")
				{
					LoadNewMoveTrigger(ss);
				}

				if (triggerStr == "Pulse Trigger")
				{
					LoadNewPulseTrigger(ss);
				}

				if (triggerStr == "Shake Trigger")
				{
					LoadNewShakeTrigger(ss);
				}

				if (triggerStr == "Fg Pulse Trigger")
				{
					LoadNewFgPulseTrigger(ss);
				}

				if (triggerStr == "Rotate Trigger")
				{
					LoadNewRotationTrigger(ss);
				}
			}
		}
		levelFile.close();
	}

	// grid pos
	const float finishPosX{ 905.f * Level::GetCellSize() };

	FinishTrigger* finishTrigger{ new FinishTrigger{ m_StartX + finishPosX, m_pLevel->GetPlayer()}};

	m_pLevel->AddTrigger(finishTrigger);
}


void TriggerManager::LoadNewMoveTrigger(std::stringstream& ss)
{
	std::string gridXStr{};
	std::string durationStr{};

	std::string targetXStr{};
	std::string targetYStr{};

	std::string isPlatformStr{};
	std::string idStr{};

	if (std::getline(ss, gridXStr, ',') && std::getline(ss, durationStr, ',') && std::getline(ss, targetXStr, ',') && std::getline(ss, targetYStr, ',') && std::getline(ss, isPlatformStr, ',') && std::getline(ss, idStr))
	{
		const float gridX{ Level::GetStartPosition().x + std::stof(gridXStr) * Level::GetCellSize()};
		const float duration{ std::stof(durationStr) };
		
		const float targetX{ std::stof(targetXStr) };
		const float targetY{ std::stof(targetYStr) };

		const int id{ std::stoi(idStr) };

		const bool isPlatform{ isPlatformStr == "True" };

		if (isPlatform)
		{
			AddNewMovePlatform(gridX, duration, targetX, targetY, id);
		}

		else
		{
			AddNewMoveObstacle(gridX, duration, targetX, targetY, id);
		}
	}
}

void TriggerManager::LoadNewRotationTrigger(std::stringstream& ss)
{
	std::string gridXStr{};
	std::string durationStr{};

	std::string targetRotationStr{};
	
	std::string idStr{};

	if (std::getline(ss, gridXStr, ',') && std::getline(ss, durationStr, ',') && std::getline(ss, targetRotationStr, ',') && std::getline(ss, idStr))
	{
		const float gridX{ Level::GetStartPosition().x + std::stof(gridXStr) * Level::GetCellSize()};
		const float duration{ std::stof(durationStr) };
		
		const float targetRot{ std::stof(targetRotationStr) };
		
		const int id{ std::stoi(idStr) };

		AddNewRotationTrigger(gridX, duration, targetRot, id);
	}
}

void TriggerManager::AddNewMoveTrigger(float xPosition, float duration)
{

}

void TriggerManager::LoadNewPulseTrigger(std::stringstream& ss)
{
	std::string gridXStr{};

	std::string hueStr{};
	std::string satStr{};
	std::string valStr{};

	std::string fadeInStr{};
	std::string holdStr{};
	std::string fadeOutStr{};

	std::string addingHsvStr{};
	std::string colorStr{};

	if (std::getline(ss, gridXStr, ',') && std::getline(ss, hueStr, ',') && std::getline(ss, satStr, ',') && std::getline(ss, valStr, ',') && std::getline(ss, fadeInStr, ',') && std::getline(ss, holdStr, ',') && std::getline(ss, fadeOutStr, ',') && std::getline(ss, addingHsvStr, ',') && std::getline(ss, colorStr))
	{
		const float gridX{ std::stof(gridXStr) };

		const float hue{ std::stof(hueStr) };
		const float sat{ std::stof(satStr) };
		const float val{ std::stof(valStr) };

		const float fadeIn{ std::stof(fadeInStr) };
		const float hold{ std::stof(holdStr) };
		const float fadeOut{ std::stof(fadeOutStr) };

		const bool addingHsv{ addingHsvStr[0] == 'T' };
		const bool isColor{ colorStr[0] == 'T' };

		const float cellSize{ Level::GetCellSize() };
		const float startX{ Level::GetStartPosition().x };
		const float startY{ Level::GetStartPosition().y };

		const float positionX{ startX + (gridX + 0.5f) * cellSize };

		const HSV3f pulseHsv{ hue, sat, val };
		const Color4f pulseColor{ hue, sat, val, 1.f };

		if (isColor)
		{
			AddNewPulseTrigger(positionX, fadeIn, hold, fadeOut, pulseColor);
		}

		else
		{
			AddNewPulseTrigger(positionX, fadeIn, hold, fadeOut, pulseHsv, addingHsv);
		}
	}
}

void TriggerManager::AddNewPulseTrigger(float xPosition, float fadeInTime, float holdTime, float fadeOutTime, const HSV3f& pulseHsv, bool addingHsv)
{
	BgPulseColorTrigger* newTrigger{ new BgPulseColorTrigger{ xPosition, m_pLevel->GetPlayer(), m_pBackground, fadeInTime, holdTime, fadeOutTime, pulseHsv, addingHsv } };

	m_pLevel->AddTrigger(newTrigger);
}

void TriggerManager::AddNewPulseTrigger(float xPosition, float fadeInTime, float holdTime, float fadeOutTime, const Color4f& pulseColor)
{
	BgPulseColorTrigger* newTrigger{ new BgPulseColorTrigger{ xPosition, m_pLevel->GetPlayer(), m_pBackground, fadeInTime, holdTime, fadeOutTime, pulseColor } };

	m_pLevel->AddTrigger(newTrigger);
}

void TriggerManager::LoadNewFgPulseTrigger(std::stringstream& ss)
{
	std::string gridXStr{};

	std::string hueStr{};
	std::string satStr{};
	std::string valStr{};

	std::string fadeInStr{};
	std::string holdStr{};
	std::string fadeOutStr{};

	std::string addingHsvStr{};
	std::string colorStr{};

	std::string idStr{};

	if (
		std::getline(ss, gridXStr, ',') && std::getline(ss, hueStr, ',') 
		&& std::getline(ss, satStr, ',') && std::getline(ss, valStr, ',') 
		&& std::getline(ss, fadeInStr, ',') && std::getline(ss, holdStr, ',') 
		&& std::getline(ss, fadeOutStr, ',') && std::getline(ss, addingHsvStr, ',') 
		&& std::getline(ss, colorStr, ',') && std::getline(ss, idStr))
	{
		const float gridX{ std::stof(gridXStr) };

		const float hue{ std::stof(hueStr) };
		const float sat{ std::stof(satStr) };
		const float val{ std::stof(valStr) };

		const float fadeIn{ std::stof(fadeInStr) };
		const float hold{ std::stof(holdStr) };
		const float fadeOut{ std::stof(fadeOutStr) };

		const bool addingHsv{ addingHsvStr[0] == 'T' };
		const bool isColor{ colorStr[0] == 'T' };
		const int id{ std::stoi(idStr) };

		const float cellSize{ Level::GetCellSize() };
		const float startX{ Level::GetStartPosition().x };
		const float startY{ Level::GetStartPosition().y };

		const float positionX{ startX + (gridX + 0.5f) * cellSize };

		const HSV3f pulseHsv{ hue, sat, val };
		const Color4f pulseColor{ hue, sat, val, 1.f };

		if (isColor)
		{
			AddNewFgPulseTrigger(positionX, fadeIn, hold, fadeOut, pulseColor, id);
		}

		else
		{
			AddNewFgPulseTrigger(positionX, fadeIn, hold, fadeOut, pulseHsv, addingHsv, id);
		}
	}
}

void TriggerManager::AddNewFgPulseTrigger(float xPosition, float fadeInTime, float holdTime, float fadeOutTime, const HSV3f& pulseHsv, bool addingHsv, int id)
{
	FgPulseColorTrigger* newTrigger{ new FgPulseColorTrigger{ xPosition, m_pLevel->GetPlayer(), GetForegroundFromId(id), fadeInTime, holdTime, fadeOutTime, pulseHsv, addingHsv } };

	m_pLevel->AddTrigger(newTrigger);
}

void TriggerManager::AddNewFgPulseTrigger(float xPosition, float fadeInTime, float holdTime, float fadeOutTime, const Color4f& pulseColor, int id)
{
	FgPulseColorTrigger* newTrigger{ new FgPulseColorTrigger{ xPosition, m_pLevel->GetPlayer(), GetForegroundFromId(id), fadeInTime, holdTime, fadeOutTime, pulseColor } };

	m_pLevel->AddTrigger(newTrigger);
}

void TriggerManager::AddNewMovePlatform(float gridX, float duration, float targetX, float targetY, int id)
{
	std::vector<Platform*> platforms{ m_pLevel->GetPlatforms() };

	int low{ 0 };
	int high{ static_cast<int>(platforms.size()) - 1 };
	int mid{};

	while (low <= high)
	{
		mid = (high + low) / 2;

		if (platforms[mid]->GetID() == id)
		{
			break;
		}

		if (platforms[mid]->GetID() < id)
		{
			low = mid + 1;
		}

		else
		{
			high = mid - 1;
		}
	}

	const Vector2f targetPosition
	{
		platforms[mid]->GetPosition().x + targetX * Level::GetCellSize(),
		platforms[mid]->GetPosition().y + targetY * Level::GetCellSize(),
	};

	MoveObjectTrigger* newTrigger{ new MoveObjectTrigger{ gridX, m_pLevel->GetPlayer(), platforms[mid]->GetPositionPtr(), targetPosition, duration } };

	m_pLevel->AddTrigger(newTrigger);
}

void TriggerManager::AddNewMoveObstacle(float gridX, float duration, float targetX, float targetY, int id)
{
	std::vector<Obstacle*> obstacles{ m_pLevel->GetObstacles() };

	int low{ 0 };
	int high{ static_cast<int>(obstacles.size()) - 1 };
	int mid{};

	while (low <= high)
	{
		mid = (high + low) / 2;

		if (obstacles[mid]->GetID() == id)
		{
			break;
		}

		if (obstacles[mid]->GetID() < id)
		{
			low = mid + 1;
		}

		else
		{
			high = mid - 1;
		}
	}

	const Vector2f targetPosition
	{
		obstacles[mid]->GetPosition()->x + targetX * Level::GetCellSize(),
		obstacles[mid]->GetPosition()->y + targetY * Level::GetCellSize(),
	};

	MoveObjectTrigger* newTrigger{ new MoveObjectTrigger{ gridX, m_pLevel->GetPlayer(), obstacles[mid]->GetPosition(), targetPosition, duration } };

	m_pLevel->AddTrigger(newTrigger);
}

void TriggerManager::AddNewRotationTrigger(float gridX, float duration, float targetRotation, int id)
{
	std::vector<Obstacle*> obstacles{ m_pLevel->GetObstacles() };

	int low{ 0 };
	int high{ static_cast<int>(obstacles.size()) - 1 };
	int mid{};

	while (low <= high)
	{
		mid = (high + low) / 2;

		if (obstacles[mid]->GetID() == id)
		{
			break;
		}

		if (obstacles[mid]->GetID() < id)
		{
			low = mid + 1;
		}

		else
		{
			high = mid - 1;
		}
	}

	RotateTrigger* newTrigger{ new RotateTrigger{ gridX, m_pLevel->GetPlayer(), dynamic_cast<SpinningFire*>(obstacles[mid])->GetRotation(), targetRotation, duration } };

	m_pLevel->AddTrigger(newTrigger);
}

ForegroundColor* TriggerManager::GetForegroundFromId(int id) const
{
	std::vector<ForegroundColor*> foregrounds{ m_pLevel->GetForegrounds() };

	int low{ 0 };
	int high{ static_cast<int>(foregrounds.size()) - 1 };
	int mid{};

	while (low <= high)
	{
		mid = (high + low) / 2;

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
