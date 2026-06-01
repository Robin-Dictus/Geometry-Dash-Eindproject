#pragma once

class Level;
class Texture;
class Player;

struct PortalData
{
	enum class Type
	{
		NormalGravity,
		UpsideDownGravity,
		Shrink,
		Grow,
		Cube,
		Ship,
		Wave,
		Robot,
		Ufo,
		Spider,
		Teleportal,
	};

	float gridX;
	float gridY;

	float rotation;

	Type type;

	float gridXSecond;
	float gridYSecond;

	float rotationSecond;
};

class PortalManager final
{
public:
	explicit PortalManager(Level* pLevel);
	explicit PortalManager(const PortalManager&) = default;
	explicit PortalManager(PortalManager&&) = default;

	PortalManager& operator=(const PortalManager&) = delete;
	PortalManager& operator=(PortalManager&&) = delete;

	~PortalManager();

private:
	Level* m_pLevel{};

	Texture* m_pNormalGravityPortalTexture{};
	Texture* m_pUpsideDownPortalTexture{};
	Texture* m_pTeleportalTexture{};

	Texture* m_pMiniPortalTexture{};
	Texture* m_pNormalSizePortalTexture{};
	Texture* m_pCubePortalTexture{};
	Texture* m_pShipPortalTexture{};
	Texture* m_pWavePortalTexture{};
	Texture* m_pRobotPortalTexture{};
	Texture* m_pUfoPortalTexture{};
	Texture* m_pSpiderPortalTexture{};

	void LoadNewPortal(std::stringstream& ss);
	void AddNewPortal(const Vector2f& position, float rotation, int type, Player* pPlayer);
	void AddPortals();

	void LoadTextures();
	void DeleteTextures();
};