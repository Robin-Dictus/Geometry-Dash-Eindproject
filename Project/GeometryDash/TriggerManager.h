#pragma once
#include "HSV4f.h"

class Level;
class Background;
class Camera;
class ForegroundColor;

class TriggerManager final
{
public:
	TriggerManager(Level* pLevel, Background* pBackground, Camera* pCamera);

private:
	Level* m_pLevel{};
	Background* m_pBackground{};
	Camera* m_pCamera{};

	void LoadNewBgTrigger(std::stringstream& ss);
	void AddNewBgTrigger(float xPosition, float duration, const Color4f& transColor);

	void LoadNewFgTrigger(std::stringstream& ss);
	void AddNewFgTrigger(float xPosition, float duration, const Color4f& transColor, int id);

	void LoadNewPulseTrigger(std::stringstream& ss);
	void AddNewPulseTrigger(float xPosition, float fadeInTime, float holdTime, float fadeOutTime, const HSV4f& pulseHsv, bool addingHsv);
	void AddNewPulseTrigger(float xPosition, float fadeInTime, float holdTime, float fadeOutTime, const Color4f& pulseColor);

	void LoadNewFgPulseTrigger(std::stringstream& ss);
	void AddNewFgPulseTrigger(float xPosition, float fadeInTime, float holdTime, float fadeOutTime, const HSV4f& pulseHsv, bool addingHsv, int id);
	void AddNewFgPulseTrigger(float xPosition, float fadeInTime, float holdTime, float fadeOutTime, const Color4f& pulseColor, int id);

	void LoadNewMoveTrigger(std::stringstream& ss);
	void AddNewMoveTrigger(float xPosition, float duration);

	void AddNewMovePlatform(float gridX, float duration, float targetX, float targetY, int id);
	void AddNewMoveObstacle(float gridX, float duration, float targetX, float targetY, int id);
	
	void LoadNewShakeTrigger(std::stringstream& ss);
	void AddNewShakeTrigger(float gridX, float amplitude, float duration);
	
	void AddTriggers();

	ForegroundColor* GetForegroundFromId(int id) const;
};