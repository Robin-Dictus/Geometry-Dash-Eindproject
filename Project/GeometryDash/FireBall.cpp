#include "pch.h"
#include "Sprite.h"
#include "FireBall.h"
#include "Player.h"
#include <iostream>

const int	FireBall::m_AmountColumns{ 1 };
const int	FireBall::m_AmountFrames{ 1 };
const float FireBall::m_Fps{ 24.f };
float		FireBall::m_SpriteWidth{};

const float FireBall::m_TargetHeight{ 35.f };
int			FireBall::m_NumInstances{ 0 };
Sprite*		FireBall::m_pSprite{ nullptr };

FireBall::FireBall(const Vector2f& position, int id, float rotation)
	: Obstacle(position, "", id)
	, m_Rotation{ rotation }
	, m_StartPos{ position }
{
	++m_NumInstances;

	if (m_pSprite == nullptr)
	{
		m_pSprite = new Sprite
		{
			"fireball sheet.png",
			m_AmountColumns,
			m_AmountFrames,
			1.f / m_Fps
		};

		const float aspectRatio{ m_pSprite->GetFrameWidth() / m_pSprite->GetFrameHeight() };
		m_SpriteWidth = m_TargetHeight * aspectRatio;
	}
}

FireBall::FireBall(float x, float y, int id, float rotation)
	: FireBall(Vector2f{ x, y }, id, rotation)
{
}

FireBall::~FireBall()
{
	--m_NumInstances;

	if (m_NumInstances == 0)
	{
		delete m_pSprite;
		m_pSprite = nullptr;
	}
}

void FireBall::Draw() const
{
	glPushMatrix();
	{
		const Vector2f position{ *GetPosition() };

		glTranslatef(position.x, position.y, 0.f);
		glRotatef(m_Rotation + 90.f, 0.f, 0.f, 1.f);
		glTranslatef(-m_SpriteWidth / 2, -m_TargetHeight / 2, 0.f);

		const Color4f drawColor{ 1.f, 0.66f, 0.f, 1.f };

		m_pSprite->Draw(Vector2f{ 0.f, 0.f }, m_SpriteWidth, m_TargetHeight, drawColor);
	}
	glPopMatrix();
}

void FireBall::Update(float deltaTime)
{
	m_pSprite->Update(deltaTime);
}

bool FireBall::IsColliding(Player* player) const
{
	return utils::IsOverlapping(GetRect(), Circlef{ player->GetShape().center, player->GetShape().radius * 0.75f });
}

void FireBall::Reset()
{
	SetPosition(m_StartPos);
}

Rectf FireBall::GetRect() const
{
	const Rectf bounds
	{
		GetPosition()->x,
		GetPosition()->y,
		m_SpriteWidth,
		m_TargetHeight
	};

	return bounds;
}