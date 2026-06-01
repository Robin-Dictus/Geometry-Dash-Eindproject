#include "pch.h"
#include "Spider.h"
#include "Level.h"
#include "Platform.h"
#include "utils.h"
#include "Vector2f.h"
#include "Input.h"
#include "Sprite.h"

Spider::Spider(Level* pLevel, Input* pInput)
	: GameMode(pInput)
	, m_pLevel{ pLevel }
{
	m_pWalkingSprite = new Sprite{ "spider sheets/walking.png", 3, 5, 1 / 25.f, true };
	m_pFallingSprite = new Sprite{ "spider sheets/falling.png", 3, 5, 1 / 25.f, true };
}

Spider::~Spider()
{
	delete m_pWalkingSprite;
	m_pWalkingSprite = nullptr;

	delete m_pFallingSprite;
	m_pFallingSprite = nullptr;
}

void Spider::Draw() const
{
	glPushMatrix();
	{
		DrawTrail();
		m_Trail.Draw(GetPosition());

		if (IsGravityFlipped())
		{
			glScalef(1.f, -1.f, 1.f);
			glTranslatef(0.f, -GetPosition().y * 2, 0.f);
		}

		DrawCorrectAnimation();
	}
	glPopMatrix();
}

void Spider::Update(float deltaTime)
{
	GameMode::Update(deltaTime);

	HandleCurrentState(deltaTime);

	if (!IsHoldingJumpKey() && !IsOnGround())
	{
		m_ReleasedJumpMidair = true;
	}

	if (IsOnGround())
	{
		m_ReleasedJumpMidair = false;
	}

	if (IsHavingEffect())
	{
		m_Trail.Reset(GetPosition());
	}

	m_Trail.Update(GetVelocity().x * deltaTime);
}

void Spider::HandleInput(float deltaTime)
{
	if ((PressedJumpKey() || (IsHoldingJumpKey() && m_ReleasedJumpMidair)) && IsOnGround())
	{
		m_Trail.StartNewSegment(GetPosition());
		ExecuteBehaviour(deltaTime);
	}
}

void Spider::ExecuteBehaviour(float deltaTime = 0.f)
{
	if (HitAnyPlatform(m_pLevel))
	{
		SetGravityFlipped(!IsGravityFlipped());
		SetCollisionPosition(hit.intersectPoint.y);
		SetPosition(Vector2f{ hit.intersectPoint.x, hit.intersectPoint.y + GetRadius() * static_cast<float>(GetGravityScale()) });
		m_Trail.StartNewSegment(GetPosition());
	}

	if (HitAnyObstacle(m_pLevel))
	{
		m_pLevel->KillPlayer();
	}
}

bool Spider::HitAnyPlatform(Level* pLevel)
{
	float minHeight{ 999.f };
	float currentYPos{ 0.f };

	const Vector2f startPos{ GetPosition() };
	const Vector2f endPos{ startPos + Vector2f{ 0.f, m_RayDistance } * static_cast<float>(GetGravityScale()) };

	bool foundPlatform{ false };
	bool hasToKillPlayer{ false };
	
	for (Platform* pPlatform : pLevel->GetPlatforms())
	{
		const Rectf rect{ pPlatform->GetRect() };
		const Circlef shape
		{
			GetPosition().x,
			GetPosition().y,
			GetRadius()
		};

		std::vector<Vector2f> vertices
		{
			Vector2f{ rect.left, rect.bottom },
			Vector2f{ rect.left, rect.bottom + rect.height},
			Vector2f{ rect.left + rect.width, rect.bottom + rect.height},
			Vector2f{ rect.left + rect.width, rect.bottom},
		};

		if (utils::Raycast(vertices, startPos, endPos, hit))
		{
			
			if (pPlatform->IsObstacle())
			{
				hasToKillPlayer = true;
			}
			
			if (std::abs(hit.intersectPoint.y - startPos.y) < minHeight)
			{
				minHeight = hit.intersectPoint.y - startPos.y;
				currentYPos = hit.intersectPoint.y;
				hasToKillPlayer = false;
			}

			foundPlatform = true;
		}
	}

	if (foundPlatform)
	{
		hit.intersectPoint.y = currentYPos;
		return true;
	}

	if (hasToKillPlayer)
	{
		pLevel->KillPlayer();
		return false;
	}

	return foundPlatform;
}

bool Spider::HitAnyObstacle(Level* pLevel)
{
	const Circlef shape
	{
		GetPosition().x,
		GetPosition().y,
		GetRadius()
	};

	bool foundPlatform{ false };

	const Vector2f startPos{ GetPosition() };
	const Vector2f endPos{ startPos + Vector2f{ 0.f, m_RayDistance } * static_cast<float>(GetGravityScale()) };

	for (Obstacle* obstacle : pLevel->GetObstacles())
	{
		std::vector<Vector2f> vertices{ obstacle->GetVertices() };

		if (utils::Raycast(vertices, startPos, endPos, hit))
		{
			pLevel->KillPlayer();
			return true;
		}
	}

	return foundPlatform;
}

void Spider::HandleRotation(float deltaTime)
{
	// fucking nothing bruh
}

void Spider::DrawCorrectAnimation() const
{
	switch (m_CurrentState)
	{
	case State::Walking:
		m_pWalkingSprite->Draw(GetPosition() + m_DrawOffset / m_Scale, m_Scale);
		break;

	case State::Falling:
		m_pFallingSprite->Draw(GetPosition() + m_DrawOffset / m_Scale, m_Scale);
		break;
	}
}

void Spider::HandleCurrentState(float deltaTime)
{
	if (IsOnGround())
	{
		m_CurrentState = State::Walking;
	}

	else
	{
		m_CurrentState = State::Falling;
	}

	switch (m_CurrentState)
	{
	case State::Walking:
		m_pFallingSprite->Reset();
		m_pWalkingSprite->Update(deltaTime);
		break;

	case State::Falling:
		m_pWalkingSprite->Reset();
		m_pFallingSprite->Update(deltaTime);
		break;
	}
}

void Spider::Reset()
{
	ClearTrail();
}

void Spider::ClearTrail()
{
	GetTrail().Clear();
	m_Trail.Clear();
}

void Spider::ResetTrail()
{
	GetTrail().Reset(GetPosition());
	m_Trail.Reset(GetPosition());
}
