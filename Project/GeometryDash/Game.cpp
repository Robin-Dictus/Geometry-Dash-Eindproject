#include "pch.h"
#include "Game.h"
#include "Sprite.h"
#include <iostream>

Game::Game( const Window& window ) 
	:BaseGame{ window }
{
	Initialize();
}

Game::~Game( )
{
	Cleanup( );
}

void Game::Initialize()
{
	m_Level->SetCellSize(BaseGame::GetViewPort().height);

	m_IsLoading = true;

	m_pBgTexture = new Texture{ "bg.png" };

	const float startX{ 200.f };
	const float startY{ 125.f };

	const Vector2f testingPosition
	{
		startX + (337.f * 50.f),
		startY + (320.f)
	};

	m_pPlayer = new Player{ BaseGame::GetViewPort().width * 0.2f, 125.f };

	//m_pPlayer = new Player{ testingPosition };
	
	m_Level = new Level
	{
		m_pPlayer
	};

	m_pBackground = new Background{ m_pPlayer, m_pBgTexture };

	m_Camera = new Camera{ BaseGame::GetViewPort().width, BaseGame::GetViewPort().height };

	m_pForegroundManager	= new ForegroundManager{ m_Level };
	m_pObstacleManager		= new ObstacleManager{ m_Level };
	m_pPlatformManager		= new PlatformManager{ m_Level };
	m_pOrbManager			= new OrbManager{ m_Level };
	m_pPadManager			= new PadManager{ m_Level };
	m_pPortalManager		= new PortalManager{ m_Level };
	m_pTriggerManager		= new TriggerManager{ m_Level, m_pBackground, m_Camera };
	m_pSpeedTriggerManager	= new SpeedTriggerManager{ m_Level };

	m_HasAlmostLoaded = true;

	//m_pGreenOrb = new GreenOrb{ Vector2f{ 3600.f, 200.f }, m_pGreenOrbTexture, m_Level };
	//m_Level->AddOrb(m_pGreenOrb);
	
}

void Game::Cleanup( )
{
	delete m_Camera;
	delete m_pObstacleManager;
	delete m_pPlatformManager;
	delete m_pOrbManager;
	delete m_pPadManager;
	delete m_pPortalManager;
	delete m_pTriggerManager;
	delete m_pSpeedTriggerManager;
	delete m_pForegroundManager;

	delete m_Level;
	m_Level = nullptr;

	delete m_pBackground;
	delete m_pPlayer;
}

void Game::Update( float elapsedSec )
{
	if (m_IsLoading || m_HasAlmostLoaded)
	{
		m_ExtraLoadTimer += elapsedSec;

		if (m_ExtraLoadTimer >= m_ExtraLoadTimeDelay)
		{
			m_Level->Reset();
			m_IsLoading = false;
			m_HasAlmostLoaded = false;
		}
	}

	else
	{
		if (!m_pPlayer->HasWon())
		{
			m_Camera->Update(elapsedSec);
		}
		m_Level->Update(elapsedSec);
		m_pPlayer->Update(elapsedSec);
		m_pBackground->Update(elapsedSec);

		m_pPlayer->GetInput()->Update();
	}
}

void Game::Draw( ) const
{
	if (!m_IsLoading && !m_HasAlmostLoaded)
	{
		ClearBackground();

		m_pBackground->Draw();
		m_Camera->Aim(BaseGame::GetViewPort().width, 200.f, m_pPlayer->GetShape().center);
		m_Level->Draw();

		m_Camera->Reset();
	}
}

void Game::ProcessKeyDownEvent( const SDL_KeyboardEvent & e )
{
	//std::cout << "KEYDOWN event: " << e.keysym.sym << std::endl;
}

void Game::ProcessKeyUpEvent( const SDL_KeyboardEvent& e )
{
	//std::cout << "KEYUP event: " << e.keysym.sym << std::endl;
	//switch ( e.keysym.sym )
	//{
	//case SDLK_LEFT:
	//	//std::cout << "Left arrow key released\n";
	//	break;
	//case SDLK_RIGHT:
	//	//std::cout << "`Right arrow key released\n";
	//	break;
	//case SDLK_1:
	//case SDLK_KP_1:
	//	//std::cout << "Key 1 released\n";
	//	break;
	//}
}

void Game::ProcessMouseMotionEvent( const SDL_MouseMotionEvent& e )
{
	//std::cout << "MOUSEMOTION event: " << e.x << ", " << e.y << std::endl;
}

void Game::ProcessMouseDownEvent( const SDL_MouseButtonEvent& e )
{
	//m_pInput->SetMouseButtonDown(e.button, true);
	m_pPlayer->GetInput()->SetMouseButtonDown(e.button, true);
}

void Game::ProcessMouseUpEvent( const SDL_MouseButtonEvent& e )
{
	//m_pInput->SetMouseButtonDown(e.button, false);
	m_pPlayer->GetInput()->SetMouseButtonDown(e.button, false);
}

void Game::ClearBackground( ) const
{
	glClearColor( 0.0f, 0.0f, 0.3f, 1.0f );
	glClear( GL_COLOR_BUFFER_BIT );
}
