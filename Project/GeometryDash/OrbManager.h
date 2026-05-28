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

class OrbManager
{
public:
	OrbManager(Level* pLevel);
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