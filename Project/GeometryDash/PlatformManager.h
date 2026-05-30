#pragma once
#include "Level.h"
#include "Texture.h"
#include <vector>

struct PlatformData
{
	int sizeX;
	int sizeY;

	float gridPosX;
	float gridPosY;
};

class PlatformManager
{
public:
	explicit PlatformManager(Level* pLevel);
	~PlatformManager();

private:
	Level* m_pLevel;
	Texture* m_pTileTexture1{};
	Texture* m_pTileTexture2{};
	Texture* m_pTileTexture3{};

	Texture* m_pLavaTileTexture{};

	Texture* m_pFloorTexture{};

	Texture* m_pSideTexture1{};
	Texture* m_pWavePlatformTexture1{};
	Texture* m_pWavePlatformTexture2{};

	std::vector<Texture*> m_TileTextures{};

	void AddNewPlatform(std::stringstream& ss);
	void AddWavePlatforms();
	void AddPlatforms();

	ForegroundColor* GetForegroundFromId(int id) const;
};