#pragma once
#include <vector>

class Level;
class Texture;

class SpeedTriggerManager final
{
public:
	SpeedTriggerManager(Level* pLevel);
	~SpeedTriggerManager();

private:
	Level* m_pLevel;

	Texture* m_pSlowTriggerTexture{};
	Texture* m_pNormalTriggerTexture{};
	Texture* m_pFastTriggerTexture{};

	void AddNewTrigger(std::stringstream& ss);
	void AddTriggers();
};