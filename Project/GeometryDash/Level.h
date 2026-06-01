#pragma once
#include "Vector2f.h"
#include "Player.h"
#include "Obstacle.h"
#include "Platform.h"
#include "Orb.h"
#include "Texture.h"
#include "Portal.h"
#include "SoundStream.h"
#include "WavePlatform.h"
#include <vector>

class Pad;
class Trigger;
class PlayerSpeedModifier;
class ForegroundColor;

class Level final
{
public:
	explicit Level() = delete;
	explicit Level(Player* player);
	explicit Level(const Level&) = delete;
	explicit Level(Level&&) = delete;

	Level& operator=(const Level&) = delete;
	Level& operator=(Level&&) = delete;

	~Level();

	Vector2f GetPlayerStartPos() const;

	void AddObstacle(Obstacle* obstacle);
	void AddOrb(Orb* orb);
	void AddPlatform(Platform* platform);
	void AddWavePlatform(WavePlatform* wavePlatform);
	void AddPad(Pad* pad);
	void AddPortal(Portal* portal);
	void AddTrigger(Trigger* trigger);
	void AddSpeedTrigger(PlayerSpeedModifier* trigger);
	void AddForegroundColor(ForegroundColor* color);

	static void SetColor(const Color4f& color);
	void SetColor(float r, float g, float b);
	void SetWidthHeight(float width, float height);
	void Reset();
	static void SetCellSize(float windowHeight);

	static float GetCellSize();
	static Color4f GetColor();
	Player* GetPlayer();

	void KillPlayer();

	SoundStream* GetBgMusic() const;

	std::vector<Obstacle*> GetObstacles() const;
	std::vector<Platform*> GetPlatforms() const;
	std::vector<ForegroundColor*> GetForegrounds() const;

	static Vector2f GetStartPosition();

	void Update(float deltaTime);
	void Draw() const;

private:
	Player* m_pPlayer;
	Vector2f m_PlayerStartPosition{};

	const float m_MinCollisionDist{ 50.f };

	std::vector<Obstacle*> m_ObstacleVector{};
	std::vector<Orb*> m_pOrbVector{};
	std::vector<Pad*> m_pPadVector{};
	std::vector<Platform*> m_PlatformVector{};
	std::vector<WavePlatform*> m_WavePlatformVector{};
	std::vector<Portal*> m_pPortalVector{};
	std::vector<Trigger*> m_pTriggerVector{};
	std::vector<PlayerSpeedModifier*> m_pPlayerSpeedModifierVector{};
	std::vector<ForegroundColor*> m_ForegroundColors{};

	SoundStream* m_BgMusic{ new SoundStream{ "fingerdash.mp3" } };

	static const Color4f m_StartColor;
	static Color4f m_CurrentColor;

	float m_WindowWidth{};
	float m_WindowHeight{};

	static float m_StartGridX;
	static float m_StartGridY;

	static float m_GridCellSize;

	bool IsOnScreen(const Rectf& platformRect) const;
	bool IsOnScreen(const std::vector<Vector2f> vertices) const;

	void UpdateObstacles(float deltaTime);
	void UpdateOrbs(float deltaTime);
	void UpdatePlatforms(float deltaTime);
	void UpdateWavePlatforms();
	void UpdatePortals(float deltaTime);
	void UpdatePads(float deltaTime);
	void UpdateTriggers(float deltaTime);
	void UpdatePlayerSpeedModifiers();
	void UpdateForegrounds(float deltaTime);

	void DrawObstacles() const;
	void DrawOrbs() const;
	void DrawPlatforms() const;
	void DrawWavePlatforms() const;
	void DrawPortals() const;
	void DrawPads() const;
	void DrawPlayerSpeedModifiers() const;
};

