#include "pch.h"
#include "Level.h"
#include "Camera.h"
#include "Pad.h"
#include "Game.h"
#include "BaseGame.h"
#include "Player.h"
#include "Trigger.h"
#include "PlayerSpeedModifier.h"
#include "Background.h"
#include <iostream>

float Level::m_GridCellSize{ 50.f };
float Level::m_StartGridX{ 4.f };
float Level::m_StartGridY{ 2.f };

const Color4f Level::m_StartColor{ 93.f / 255.f, 0.f, 78.f / 255.f, 1.f };
Color4f Level::m_CurrentColor{ Level::m_StartColor };

#pragma region Init + end

Level::Level(Player* player)
	: m_pPlayer{ player }
	, m_PlayerStartPosition{ player->GetShape().center }
{
	m_pPlayer->SetLevel(this);
	m_pPlayer->InitSpider();
	m_BgMusic->Play(false);
	m_BgMusic->Pause();
}

Level::~Level()
{
	for (Obstacle* obstacle : m_ObstacleVector)
	{
		delete obstacle;
		obstacle = nullptr;
	}

	for (Orb* orb : m_pOrbVector)
	{
		delete orb;
		orb = nullptr;
	}

	for (Platform* platform : m_PlatformVector)
	{
		delete platform;
		platform = nullptr;
	}

	for (WavePlatform* wavePlatform : m_WavePlatformVector)
	{
		delete wavePlatform;
		wavePlatform = nullptr;
	}

	for (Pad* pad : m_pPadVector)
	{
		delete pad;
		pad = nullptr;
	}
	
	for (Portal* pPortal : m_pPortalVector)
	{
		delete pPortal;
		pPortal = nullptr;
	}
	
	for (Trigger* pTrigger : m_pTriggerVector)
	{
		delete pTrigger;
		pTrigger = nullptr;
	}
	
	for (PlayerSpeedModifier* pModifier : m_pPlayerSpeedModifierVector)
	{
		delete pModifier;
		pModifier = nullptr;
	}

	for (ForegroundColor* pForegroundColor : m_ForegroundColors)
	{
		delete pForegroundColor;
		pForegroundColor = nullptr;
	}

	delete m_BgMusic;
	m_BgMusic = nullptr;
}

#pragma endregion Init + end

#pragma region Add shit

void Level::AddObstacle(Obstacle* obstacle)
{
	m_ObstacleVector.push_back(obstacle);
}

void Level::AddOrb(Orb* orb)
{
	m_pOrbVector.push_back(orb);
}

void Level::AddPlatform(Platform* platform)
{
	m_PlatformVector.push_back(platform);
}

void Level::AddWavePlatform(WavePlatform* wavePlatform)
{
	m_WavePlatformVector.push_back(wavePlatform);
}

void Level::AddPad(Pad* pad)
{
	m_pPadVector.push_back(pad);
}

void Level::AddPortal(Portal* portal)
{
	m_pPortalVector.push_back(portal);
}

void Level::AddTrigger(Trigger* trigger)
{
	m_pTriggerVector.push_back(trigger);
}

void Level::AddSpeedTrigger(PlayerSpeedModifier* trigger)
{
	m_pPlayerSpeedModifierVector.push_back(trigger);
}

void Level::AddForegroundColor(ForegroundColor* color)
{
	m_ForegroundColors.push_back(color);
}

#pragma endregion Add shit

#pragma region Getters

SoundStream* Level::GetBgMusic() const
{
	return m_BgMusic;
}

Vector2f Level::GetPlayerStartPos() const
{
	return m_PlayerStartPosition;
}

float Level::GetCellSize()
{
	return m_GridCellSize;
}

Player* Level::GetPlayer()
{
	return m_pPlayer;
}

Color4f Level::GetColor()
{
	return m_CurrentColor;
}

std::vector<Obstacle*> Level::GetObstacles() const
{
	return m_ObstacleVector;

}

std::vector<Platform*> Level::GetPlatforms() const
{
	return m_PlatformVector;
}

std::vector<ForegroundColor*> Level::GetForegrounds() const
{
	return m_ForegroundColors;
}

Vector2f Level::GetStartPosition()
{
	return Vector2f
	{
		m_StartGridX * m_GridCellSize,
		m_StartGridY * m_GridCellSize,
	};
}

#pragma endregion Getters

#pragma region Setters

void Level::SetColor(const Color4f& color)
{
	m_CurrentColor = color;
}

void Level::SetColor(float r, float g, float b)
{
	SetColor(Color4f{ r, b, g, 1.f });
}

void Level::SetWidthHeight(float width, float height)
{
	m_WindowWidth = width;
	m_WindowHeight = height;

	
}

void Level::SetCellSize(float windowHeight)
{
	m_GridCellSize = windowHeight / 10.f;
}

#pragma endregion Setters

void Level::KillPlayer()
{
	if (m_pPlayer->IsAlive())
	{
		m_BgMusic->Stop();
		m_BgMusic->Play(false);
		m_BgMusic->Pause();
		m_pPlayer->Die();
	}
}

void Level::Reset()
{
	m_pPlayer->SetVelocity(Vector2f{ 0.f, 0.f });
	m_pPlayer->SetPosition(m_PlayerStartPosition);
	m_pPlayer->SetGravityFlipped(false);
	m_pPlayer->Reset();

	m_pPlayer->ChangeMode(Player::Mode::Cube);

	Camera::m_POSITION = Vector2f{ 0.f, 0.f };
	Camera::m_DrawPosition = Vector2f{ 0.f, 0.f };
	Camera::ResetTargetYPosition();

	m_CurrentColor = m_StartColor;

	Background::Reset();

	for (Orb* orb : m_pOrbVector)
	{
		orb->Reset();
	}

	for (Obstacle* obstacle : m_ObstacleVector)
	{
		obstacle->Reset();
	}

	for (Trigger* trigger : m_pTriggerVector)
	{
		trigger->Reset();
	}

	for (Platform* platform : m_PlatformVector)
	{
		platform->Reset();
	}

	for (ForegroundColor* foreground : m_ForegroundColors)
	{
		foreground->Reset();
	}

	if (m_BgMusic->IsPlaying())
	{
		m_BgMusic->Stop();
		m_BgMusic->Play(false);
	}

	else
	{
		m_BgMusic->Resume();
	}
}

#pragma region Update objects

void Level::UpdateObstacles(float deltaTime)
{
	for (Obstacle* obstacle : m_ObstacleVector)
	{
		obstacle->Update(deltaTime);

		if (obstacle->IsColliding(m_pPlayer))
		{
			KillPlayer();
			break;
		}
	}
}

void Level::UpdateOrbs(float deltaTime)
{
	for (Orb* orb : m_pOrbVector)
	{
		orb->Update(deltaTime);
	}
}

void Level::UpdatePlatforms(float deltaTime)
{
	bool isOnAnyPlatform{ false };
	
	for (Platform* pPlatform : m_PlatformVector)
	{
		if (IsOnScreen(pPlatform->GetRect()) || pPlatform->IsObstacle())
		{
			pPlatform->Update();
			const Vector2f collisionResult{ pPlatform->DetectPlayerCollision(this) };

			if (collisionResult.y > 0.5f)
			{
				if (m_pPlayer->GetCurrentMode() == Player::Mode::Ufo)
				{
					m_pPlayer->SetVelocity(m_pPlayer->GetSpeed(), 0.f);
					m_pPlayer->SetPosition(Vector2f{ m_pPlayer->GetCurrentGameMode()->GetPosition().x, pPlatform->GetPosition().y });
				}
			}

			if (collisionResult.y < -0.5f)
			{
				if (m_pPlayer->IsGravityFlipped())
				{
					if (m_pPlayer->GetCurrentGameMode()->GetVelocity().y >= -0.1f)
					{
						isOnAnyPlatform = true;
					}
				}

				else
				{
					if (m_pPlayer->GetCurrentGameMode()->GetVelocity().y <= 0.1f)
					{
						isOnAnyPlatform = true;
					}
				}
			}
		}		
	}

	m_pPlayer->SetGrounded(isOnAnyPlatform);
}

void Level::UpdateWavePlatforms()
{
	for (WavePlatform* platform : m_WavePlatformVector)
	{
		for (const std::vector<Vector2f> vertices : platform->GetVertices())
		{
			if (IsOnScreen(vertices))
			{
				if (utils::IsOverlapping(vertices, m_pPlayer->GetShape()))
				{
					KillPlayer();
				}
			}
		}
	}
}

void Level::UpdatePads(float deltaTime)
{
	bool isOverlapping{ false };

	for (Pad* pad : m_pPadVector)
	{
		if (IsOnScreen(pad->GetBounds()))
		{
			pad->Update(deltaTime);

			if (utils::IsOverlapping(pad->GetBounds(), m_pPlayer->GetShape()))
			{
				isOverlapping = true;
			}
		}
	}
}

void Level::UpdatePortals(float deltaTime)
{
	for (Portal* portal : m_pPortalVector)
	{
		portal->Update(deltaTime);
	}
}

void Level::UpdateTriggers(float deltaTime)
{
	for (Trigger* trigger : m_pTriggerVector)
	{
		trigger->Update(deltaTime);
	}
}

void Level::UpdateForegrounds(float deltaTime)
{
	for (ForegroundColor* color : m_ForegroundColors)
	{
		color->Update(deltaTime);
	}
}

void Level::UpdatePlayerSpeedModifiers()
{
	for (PlayerSpeedModifier* modifier : m_pPlayerSpeedModifierVector)
	{
		modifier->Update();
	}
}

#pragma endregion Update objects

#pragma region Draw objects

void Level::DrawObstacles() const
{
	for (const Obstacle* obstacle : m_ObstacleVector)
	{
		if (IsOnScreen(obstacle->GetRect()))
		{
			obstacle->Draw();
		}
	}
}

void Level::DrawOrbs() const
{
	for (const Orb* orb : m_pOrbVector)
	{
		orb->Draw();
	}
}

void Level::DrawPlatforms() const
{
	for (const Platform* platform : m_PlatformVector)
	{
		if (platform->IsObstacle())
		{
			if (IsOnScreen(platform->GetRect()))
			{
				platform->Draw();
			}
		}
	}

	for (const Platform* platform : m_PlatformVector)
	{
		if (!platform->IsObstacle())
		{
			if (IsOnScreen(platform->GetRect()))
			{
				platform->Draw();
			}
		}
	}
}

void Level::DrawWavePlatforms() const
{
	for (const WavePlatform* wavePlatform : m_WavePlatformVector)
	{
		bool isOnScreen{};

		for (const std::vector<Vector2f>& vertices : wavePlatform->GetVertices())
		{
			if (IsOnScreen(vertices))
			{
				isOnScreen = true;

				break;
			}
		}

		if (isOnScreen)
		{
			wavePlatform->Draw();
		}
	}
}

void Level::DrawPads() const
{
	for (const Pad* pad : m_pPadVector)
	{
		if (IsOnScreen(pad->GetBounds()))
		{
			pad->Draw();
		}
	}
}

void Level::DrawPortals() const
{
	for (const Portal* portal : m_pPortalVector)
	{
		portal->Draw();
	}
}

void Level::DrawPlayerSpeedModifiers() const
{
	for (const PlayerSpeedModifier* modifier : m_pPlayerSpeedModifierVector)
	{
		if (IsOnScreen(modifier->GetRect()))
		{
			modifier->Draw();
		}
	}
}

#pragma endregion Draw objects

void Level::Update(float deltaTime)
{
	if (m_pPlayer->GetInput()->GetKeyDown(SDL_SCANCODE_R) && m_pPlayer->HasWon())
	{
		Reset();
	}

	UpdateObstacles(deltaTime);
	UpdateOrbs(deltaTime);
	UpdatePads(deltaTime);
	UpdatePortals(deltaTime);
	UpdatePlatforms(deltaTime);
	UpdateWavePlatforms();
	UpdateTriggers(deltaTime);
	UpdatePlayerSpeedModifiers();
	UpdateForegrounds(deltaTime);
}

void Level::Draw() const
{
	DrawPads();
	DrawPlatforms();
	DrawObstacles();
	DrawWavePlatforms();
	DrawOrbs();
	DrawPlayerSpeedModifiers();

	m_pPlayer->Draw();

	DrawPortals();
}

bool Level::IsOnScreen(const Rectf& platformRect) const
{
	const float scale{ 1.f };

	const Rectf viewport
	{
		Camera::m_DrawPosition.x - (Camera::GetScreenWidth() * (scale - 1) / 2),
		Camera::m_DrawPosition.y - (Camera::GetScreenHeight() * (scale - 1) / 2),
		Camera::GetScreenWidth() * scale,
		Camera::GetScreenHeight() * scale
	};

	return utils::IsOverlapping(viewport, platformRect);
}

bool Level::IsOnScreen(const std::vector<Vector2f> vertices) const
{
	const float width{ Camera::GetScreenWidth() };
	const float height{ Camera::GetScreenHeight() };

	const Circlef viewPort
	{
		Camera::m_DrawPosition.x + width * 0.5f,
		Camera::m_DrawPosition.y + height * 0.5f,
		width
	};

	return utils::IsOverlapping(vertices, viewPort);
}