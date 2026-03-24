#include "pch.h"
#include "Level.h"
#include "Camera.h"
#include "Pad.h"
#include "Game.h"
#include "BaseGame.h"
#include "Background.h"
#include <iostream>

float Level::m_GridCellSize{ 50.f };
Color4f Level::m_CurrentColor{ 1.f, 0.f, 0.f, 1.f };

#pragma region Init + end

Level::Level(Player* player)
	: m_pPlayer{ player }
	, m_PlayerStartPosition{ player->GetShape().center }
{
	Reset();
}

Level::~Level()
{
	for (Obstacle* obstacle : m_pObstacleVector)
	{
		delete obstacle;
	}

	for (Orb* orb : m_pOrbVector)
	{
		delete orb;
	}

	for (Platform* platform : m_pPlatformVector)
	{
		delete platform;
	}

	for (Pad* pad : m_pPadVector)
	{
		delete pad;
	}
}

#pragma endregion Init + end

#pragma region Add shit

void Level::AddObstacle(Obstacle* obstacle)
{
	m_pObstacleVector.push_back(obstacle);
}

void Level::AddOrb(Orb* orb)
{
	m_pOrbVector.push_back(orb);
}

void Level::AddPlatform(Platform* platform)
{
	m_pPlatformVector.push_back(platform);
}

void Level::AddPad(Pad* pad)
{
	m_pPadVector.push_back(pad);
}

#pragma endregion Add shit

#pragma region Getters

Vector2f Level::GetStartPos() const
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
	m_GridCellSize = windowHeight;
}

#pragma endregion Setters

void Level::Reset()
{
	m_pPlayer->SetVelocity(Vector2f{ 0.f, 0.f });
	m_pPlayer->SetPosition(m_PlayerStartPosition);

	Camera::m_POSITION = Vector2f{ 0.f, 0.f };

	Background::Reset();

	for (Orb* orb : m_pOrbVector)
	{
		orb->Reset();
	}
}

#pragma region Update objects

void Level::UpdateObstacles(float deltaTime)
{
	for (Obstacle* obstacle : m_pObstacleVector)
	{
		obstacle->Update(deltaTime);

		if (obstacle->IsColliding(m_pPlayer))
		{
			Reset();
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
	bool foundPlatform{ false };

	for (Platform* platform : m_pPlatformVector)
	{
		platform->Update(this);

		float yCollisionPos{ platform->DetectPlayerCollision(this).y };

		if (yCollisionPos != 0.f)
		{
			if (m_pPlayer->GetCurrentMode() == Player::Mode::Wave)
			{
				Reset();
				return;
			}

			if (m_pPlayer->IsGravityFlipped())
			{
				foundPlatform = yCollisionPos > 0.f;
			}

			else
			{
				foundPlatform = yCollisionPos < 0.f;
			}

			if (!foundPlatform)
			{
				Reset();
				return;
			}
		}
	}

	m_pPlayer->SetGrounded(foundPlatform);
}

void Level::UpdatePads()
{
	for (Pad* pad : m_pPadVector)
	{
		pad->Update();
	}
}

#pragma endregion Update objects

#pragma region Draw objects

void Level::DrawBackground() const
{
	Rectf rect
	{
		0.f,
		0.f,
		m_WindowWidth,
		m_WindowHeight
	};

	utils::SetColor(m_CurrentColor);

	utils::FillRect(rect);
}

void Level::DrawObstacles() const
{
	for (Obstacle* obstacle : m_pObstacleVector)
	{
		obstacle->Draw();
	}
}

void Level::DrawOrbs() const
{
	for (Orb* orb : m_pOrbVector)
	{
		orb->Draw();
	}
}

void Level::DrawPlatforms() const
{
	for (Platform* platform : m_pPlatformVector)
	{
		platform->Draw();
	}
}

void Level::DrawPads() const
{
	for (Pad* pad : m_pPadVector)
	{
		pad->Draw();
	}
}

#pragma endregion Draw objects

void Level::Update(float deltaTime)
{
	UpdateObstacles(deltaTime);
	UpdateOrbs(deltaTime);
	UpdatePlatforms(deltaTime);
	UpdatePads();
}

void Level::Draw() const
{
	DrawBackground();
	DrawObstacles();
	DrawPlatforms();
	DrawOrbs();
	DrawPads();

	m_pPlayer->Draw();
}
