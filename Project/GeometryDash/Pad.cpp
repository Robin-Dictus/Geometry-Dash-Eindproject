#include "pch.h"
#include "Pad.h"
#include "Camera.h"
#include "utils.h"

Pad::Pad(const Vector2f& position, Level* level, Texture* texture)
	:
	m_Position{ position },
	m_pLevel{ level },
	m_pTexture{ texture }
{
	m_OffsetToCamX = m_Position.x - Camera::m_POSITION.x;
	m_OffsetToCamY = m_Position.y - Camera::m_POSITION.y;

	m_PixelSize = m_pLevel->GetCellSize();
}

Pad::Pad(float x, float y, Level* level, Texture* texture)
	:
	Pad(Vector2f{ x, y }, level, texture)
{

}

Pad::~Pad()
{

}

void Pad::Draw() const
{
	m_pTexture->Draw(GetBounds());
}

void Pad::Update()
{
	Player* player{ m_pLevel->GetPlayer() };

	m_Position.x = Camera::m_POSITION.x + m_OffsetToCamX;
	m_Position.y = Camera::m_POSITION.y + m_OffsetToCamY;

	if (utils::IsOverlapping(GetBounds(), player->GetShape()) && !m_Overlapped)
	{
		m_Overlapped = true;
		ExecuteEffect();
	}

	else
	{
		m_Overlapped = false;
	}
}

void Pad::ExecuteEffect()
{

}

Level* Pad::GetLevel() const
{
	return m_pLevel;
}

Rectf Pad::GetBounds() const
{
	const float aspectRatio{ m_pTexture->GetWidth() / m_pTexture->GetHeight() };

	const Rectf bounds
	{
		m_Position.x,
		m_Position.y,
		m_PixelSize,
		m_PixelSize / aspectRatio
	};

	return bounds;
}