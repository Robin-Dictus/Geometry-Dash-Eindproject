#pragma once
#include <vector>

class Level;
class Texture;

class SpeedTriggerManager final
{
public:
	explicit SpeedTriggerManager(Level* pLevel);
	explicit SpeedTriggerManager(const SpeedTriggerManager&) = delete;
	explicit SpeedTriggerManager(SpeedTriggerManager&&) = delete;

	SpeedTriggerManager& operator=(const SpeedTriggerManager&) = delete;
	SpeedTriggerManager& operator=(SpeedTriggerManager&&) = delete;

	~SpeedTriggerManager();

private:
	Level* m_pLevel;

	Texture* m_pSlowTriggerTexture{};
	Texture* m_pNormalTriggerTexture{};
	Texture* m_pFastTriggerTexture{};

	void AddNewTrigger(std::stringstream& ss);
	void AddTriggers();
};