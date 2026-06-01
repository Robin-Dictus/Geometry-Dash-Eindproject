#pragma once
#include "Vector2f.h"
#include <vector>

class Level;
class Texture;
class Sprite;

struct OrbData
{
	enum class OrbType
	{
		Yellow,
		Green,
		Black,
		Purple,
		Red,
		Blue,
		Dash,
		DashGrav,
	};

	float gridX;
	float gridY;

	OrbType type;
};

class OrbManager final
{
public:
	explicit OrbManager(Level* pLevel);
	explicit OrbManager(const OrbManager&) = default;
	explicit OrbManager(OrbManager&&) = default;

	OrbManager& operator=(const OrbManager&) = delete;
	OrbManager& operator=(OrbManager&&) = delete;

	~OrbManager();

private:
	Level* m_pLevel;

	Texture* m_pYellowOrbText;
	Texture* m_pGreenOrbText;
	Texture* m_pBlackOrbText;
	Texture* m_pPurpleOrbText;
	Texture* m_pRedOrbText;
	Texture* m_pBlueOrbText;
	Texture* m_pDashOrbText;
	Texture* m_pDashGravOrbText;

	std::vector<Texture*> m_Textures{};

	Sprite* m_pDashAnimationSprite{};

	void LoadTextures();
	void DeleteTextures();

	void AddOrbs();
	
	void AddOrb(float gridX, float gridY, OrbData::OrbType type);
};