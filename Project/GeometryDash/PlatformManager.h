#pragma once
#include "Level.h"
#include "Texture.h"
#include <vector>

class PlatformManager final
{
public:
	explicit PlatformManager(Level* pLevel);
	explicit PlatformManager(const PlatformManager&) = default;
	explicit PlatformManager(PlatformManager&&) = default;

	PlatformManager& operator=(const PlatformManager&) = delete;
	PlatformManager& operator=(PlatformManager&&) = delete;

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