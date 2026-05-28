#pragma once
#include "BaseGame.h"
#include "Texture.h"
#include "Player.h"
#include "Level.h"
#include "Background.h"
#include "ForegroundColor.h"
#include "Input.h"
#include "Camera.h"
#include "ObstacleManager.h"
#include "PlatformManager.h"
#include "OrbManager.h"
#include "PadManager.h"
#include "BackgroundColorTrigger.h"
#include "PortalManager.h"
#include "TriggerManager.h"
#include "SpeedTriggerManager.h"
#include "ForegroundManager.h"
#include "SoundStream.h"

class Game : public BaseGame
{
public:
	explicit Game(const Window& window);
	Game(const Game& other) = delete;
	Game& operator=(const Game& other) = delete;
	Game(Game&& other) = delete;
	Game& operator=(Game&& other) = delete;
	// http://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Rh-override
	~Game();

	void Update(float elapsedSec) override;
	void Draw() const override;

	// Event handling
	void ProcessKeyDownEvent(const SDL_KeyboardEvent& e) override;
	void ProcessKeyUpEvent(const SDL_KeyboardEvent& e) override;
	void ProcessMouseMotionEvent(const SDL_MouseMotionEvent& e) override;
	void ProcessMouseDownEvent(const SDL_MouseButtonEvent& e) override;
	void ProcessMouseUpEvent(const SDL_MouseButtonEvent& e) override;

private:
	Texture* m_pBgTexture{};
	
	Camera* m_Camera{};
	Player* m_pPlayer{};

	Background* m_pBackground{};
	
	ObstacleManager* m_pObstacleManager{};
	PlatformManager* m_pPlatformManager{};
	OrbManager* m_pOrbManager{};
	PadManager* m_pPadManager{};
	PortalManager* m_pPortalManager{};
	TriggerManager* m_pTriggerManager{};
	SpeedTriggerManager* m_pSpeedTriggerManager{};
	ForegroundManager* m_pForegroundManager{};

	Level* m_Level{};

	bool m_IsLoading{};
	bool m_HasAlmostLoaded{};

	float m_ExtraLoadTimer{};
	const float m_ExtraLoadTimeDelay{ 1.f };

	// FUNCTIONS
	void Initialize();
	void Cleanup( );
	void ClearBackground( ) const;
};