#pragma once
#include "YellowPad.h"
#include "PurplePad.h"
#include "BluePad.h"
#include <vector>

class Texture;
class Level;

struct PadData
{
	enum class Type
	{
		Yellow,
		Purple,
		Blue,
		Red
	};

	float gridX;
	float gridY;

	Type type;
};

class PadManager
{
public:
	PadManager(Level* pLevel);
	~PadManager();

	void Initialize();

private:
	Level* m_pLevel;

	Texture* m_pYellowPadText;
	Texture* m_pPurplePadText;
	Texture* m_pBluePadText;
	Texture* m_pRedPadText;

	void LoadTextures();
	void DeleteTextures();

	void AddPads();
	void AddPad(float gridX, float gridY, PadData::Type type, bool flipped);
};