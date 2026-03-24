#pragma once
#include "BaseGame.h"
#include "Texture.h"
#include "Player.h"
#include "Level.h"
#include "Spike.h"
#include "Platform.h"
#include "YellowOrb.h"
#include "BlueOrb.h"
#include "GreenOrb.h"
#include "BlackOrb.h"
#include "YellowPad.h"
#include "Cube.h"
#include "Background.h"
#include "Input.h"

class Game : public BaseGame
{
public:
	explicit Game( const Window& window );
	Game(const Game& other) = delete;
	Game& operator=(const Game& other) = delete;
	Game( Game&& other) = delete;
	Game& operator=(Game&& other) = delete;
	// http://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#Rh-override
	~Game();

	void Update( float elapsedSec ) override;
	void Draw( ) const override;

	// Event handling
	void ProcessKeyDownEvent( const SDL_KeyboardEvent& e ) override;
	void ProcessKeyUpEvent( const SDL_KeyboardEvent& e ) override;
	void ProcessMouseMotionEvent( const SDL_MouseMotionEvent& e ) override;
	void ProcessMouseDownEvent( const SDL_MouseButtonEvent& e ) override;
	void ProcessMouseUpEvent( const SDL_MouseButtonEvent& e ) override;

private:
	//Cube m_Cube{};
	Texture* m_pCubeTexture{};
	Texture* m_pBgTexture{};
	Texture* m_pPlatformTiles{};

	Texture* m_pFloorTexture{};
	Platform* m_pFloorPlatform{};

	Player* m_pPlayer{};

	Background* m_pBackground{};

	Level* m_Level{};
	//Spike* m_Spike{};

	//YellowOrb* m_pFirstOrb{};
	//YellowOrb* m_pSecondOrb{};
	//BlueOrb* m_pBlueOrb{};
	//BlueOrb* m_pBlueOrb2{};
	//
	//GreenOrb* m_pGreenOrb{};
	//BlackOrb* m_pBlackOrb{};

	//YellowPad* m_pFirstPad{};
	//
	Texture* m_pSpikeTexture;
	//Texture* m_pYellowPadTexture;
	//
	Platform* m_FirstPlatform;
	//Platform* m_SecondPlatform;

	void AddObstacles();

	// FUNCTIONS
	void Initialize();
	void Cleanup( );
	void ClearBackground( ) const;
};