#include "pch.h"
#include "Game.h"
#include "Sprite.h"
#include "Mouse.h"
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
	m_pBgTexture = new Texture{ "bg.png" };

	m_pPlayer = new Player{ BaseGame::GetViewPort().width * 0.2f, 225.f };
	m_pBackground = new Background{ m_pPlayer, m_pBgTexture };

	m_Level = new Level
	{
		m_pPlayer
	};

	//m_Level->SetWidthHeight(BaseGame::GetViewPort().width, BaseGame::GetViewPort().height);
	//m_Level->SetCellSize(BaseGame::GetViewPort().height / 11.f);

	m_pSpikeTexture = new Texture{ "Obstacles/spike.png" };
	//m_pYellowPadTexture = new Texture{ "yellow pad.png" };

	//Sprite* m_pOrbSprite = new Sprite
	//{
	//	"Yellow Orb.png",
	//	1,
	//	1,
	//	1.f
	//};

	//Sprite* m_pBlueSprite = new Sprite
	//{
	//	"Blue Orb.png",
	//	1,
	//	1,
	//	1.f
	//};
	//

	//Sprite* m_pGreenSprite = new Sprite
	//{
	//	"Green Orb.png",
	//	1,
	//	1,
	//	1.f
	//};
	//
	//m_pBlackOrb = new BlackOrb
	//{
	//	Vector2f{ 560.f, 200.f },
	//	m_pOrbSprite,
	//	m_Level
	//};

	/*m_pFirstOrb = new YellowOrb
	{
		Vector2f{ 560.f, 150.f },
		m_pOrbSprite,
		m_Level
	};
	
	m_pSecondOrb = new YellowOrb
	{
		Vector2f{ 800.f, 250.f },
		m_pOrbSprite,
		m_Level
	};
	
	
	m_pBlueOrb = new BlueOrb
	{
		Vector2f{ 1700.f, 200.f },
		m_pBlueSprite,
		m_Level,
		m_pPlayer
	};
	
	m_pBlueOrb2 = new BlueOrb
	{
		Vector2f{ 1800.f, 450.f },
		m_pBlueSprite,
		m_Level,
		m_pPlayer
	};
	
	
	m_pGreenOrb = new GreenOrb
	{
		Vector2f{ 2000.f, 200.f },
		m_pGreenSprite,
		m_Level,
		m_pPlayer
	};
	*/
	//const float aspectRatio{ m_pYellowPadTexture->GetWidth() / m_pYellowPadTexture->GetHeight() };

	//m_pFirstPad = new YellowPad
	//{
	//	Vector2f{ 800.f + 500.f, 275.f + 50.f / aspectRatio },
	//	m_Level,
	//	m_pYellowPadTexture
	//};

	//m_Level->AddPad(m_pFirstPad);

	AddObstacles();
	

	m_pPlatformTiles = new Texture{ "platform tiles 1.png" };
	m_pFloorTexture = new Texture{ "floor.png" };

	std::vector<std::vector<char>> grid
	{
		{ 'M', 'M' },
		{ 'M', 'M' }
	};

	//std::reverse(grid.begin(), grid.end());

	m_FirstPlatform = new Platform{ 2, 2, Vector2f{ 1960.f, 100.f } };
	m_pFloorPlatform = new Platform{ 1000, 4, Vector2f{ 0.f, -100.f }, m_pFloorTexture };
	m_pFloorPlatform->SetActive(false);

	//m_SecondPlatform = new Platform{ 20, 2, Vector2f{ 2060.f, 400.f } };

	m_FirstPlatform->GetGrid()->SetGrid(grid, m_pPlatformTiles);
	//m_SecondPlatform->GetGrid()->SetGrid(grid);

	//m_Level->AddOrb(m_pBlackOrb);
	////m_Level->AddOrb(m_pFirstOrb);
	////m_Level->AddOrb(m_pSecondOrb);
	////m_Level->AddOrb(m_pBlueOrb);
	////m_Level->AddOrb(m_pBlueOrb2);
	////m_Level->AddOrb(m_pGreenOrb);
	////
	m_FirstPlatform->CreateRect();
	m_pFloorPlatform->CreateRect();
	//m_SecondPlatform->CreatePolygon();

	m_Level->AddPlatform(m_FirstPlatform);
	m_Level->AddPlatform(m_pFloorPlatform);

	//m_Level->AddPlatform(m_SecondPlatform);
}

void Game::AddObstacles()
{
	const Vector2f spikeStart{ 900.f, 100.f };

	for (int iterator{ 0 }; iterator < 3; ++iterator)
	{
		Spike* spike = new Spike
		{
			Vector2f{ spikeStart.x , spikeStart.y + Level::GetCellSize() * iterator }
		};

		spike->SetTexture(m_pSpikeTexture);

		m_Level->AddObstacle(spike);
	}


	Spike* spike = new Spike
	{
		Vector2f{ spikeStart.x , spikeStart.y + Level::GetCellSize() * 2 + Level::GetCellSize() * 0.6f }
	};

	spike->SetTexture(m_pSpikeTexture);

	m_Level->AddObstacle(spike);
}

void Game::Cleanup( )
{
	//delete m_FirstPlatform;
	delete m_pSpikeTexture;
	delete m_pFloorTexture;
	//delete m_pYellowPadTexture;

	delete m_Level;
	m_Level = nullptr;

	delete m_pCubeTexture;
	delete m_pBackground;
	delete m_pPlayer;

	delete m_pPlatformTiles;
}

void Game::Update( float elapsedSec )
{
	if (m_pPlayer->GetInput()->GetKeyDown(SDL_SCANCODE_Q))
	{
		int nextMode{ static_cast<int>(m_pPlayer->GetCurrentMode()) + 1 };
		
		if (nextMode >= 4)
		{
			m_pPlayer->ChangeMode(Player::Mode::Cube);
		}

		else
		{
			m_pPlayer->ChangeMode(static_cast<Player::Mode>(nextMode));
		}
	}

	if (m_pPlayer->GetInput()->GetKeyDown(SDL_SCANCODE_R))
	{
		m_pBackground->SetThemeColor(Color4f{ 1.f, 0.f, 0.f, 1.f }, 0.5f);
	}

	if (m_pPlayer->GetInput()->GetKeyDown(SDL_SCANCODE_G))
	{
		m_pBackground->SetThemeColor(Color4f{ 0.f, 1.f, 0.f, 1.f }, 0.5f);
	}
	
	if (m_pPlayer->GetInput()->GetKeyDown(SDL_SCANCODE_B))
	{
		m_pBackground->SetThemeColor(Color4f{ 0.f, 0.f, 1.f, 1.f }, 0.5f);
	}

	m_pPlayer->Update(elapsedSec);
	m_pBackground->Update(elapsedSec);

	m_Level->Update(elapsedSec);
}

void Game::Draw( ) const
{
	ClearBackground( );
	m_pBackground->Draw();
	m_pPlayer->Draw();
	m_Level->Draw();

	//utils::FillRect(m_Cube.GetPosition(), 50.f, 50.f);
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
	Mouse::POSITION = Vector2f
	{
		static_cast<float>(e.x),
		static_cast<float>(e.y)
	};
	//std::cout << "MOUSEMOTION event: " << e.x << ", " << e.y << std::endl;
}

void Game::ProcessMouseDownEvent( const SDL_MouseButtonEvent& e )
{
	//m_pInput->SetMouseButtonDown(e.button, true);
	//m_pPlayer->GetInput()->SetMouseButtonDown(e.button, true);
}

void Game::ProcessMouseUpEvent( const SDL_MouseButtonEvent& e )
{
	//m_pInput->SetMouseButtonDown(e.button, false);
	//m_pPlayer->GetInput()->SetMouseButtonDown(e.button, false);
}

void Game::ClearBackground( ) const
{
	glClearColor( 0.0f, 0.0f, 0.3f, 1.0f );
	glClear( GL_COLOR_BUFFER_BIT );
}
