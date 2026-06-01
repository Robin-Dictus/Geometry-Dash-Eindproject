#pragma once
#include "YellowPad.h"
#include "PurplePad.h"
#include "BluePad.h"
#include <vector>

class Texture;
class Level;

class PadManager final
{
public:
	explicit PadManager(Level* pLevel);
	explicit PadManager(const PadManager&) = delete;
	explicit PadManager(PadManager&&) = delete;

	PadManager& operator=(const PadManager&) = delete;
	PadManager& operator=(PadManager&&) = delete;

	~PadManager();

	void Initialize();

private:
	enum class Type
	{
		Yellow,
		Purple,
		Blue,
		Red
	};

	Level* m_pLevel;

	Texture* m_pYellowPadText;
	Texture* m_pPurplePadText;
	Texture* m_pBluePadText;
	Texture* m_pRedPadText;

	void LoadTextures();
	void DeleteTextures();

	void AddPads();
	void AddPad(float gridX, float gridY, Type type, bool flipped);
};