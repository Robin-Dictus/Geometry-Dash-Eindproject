#include "pch.h"
#include "Sprite.h"
#include <iostream>

#pragma region Init + end

Sprite::Sprite(const std::string& path, int cols, int frames, float fps, bool isLooping)
	: m_Cols{ cols }
	, m_Frames{ frames }
	, m_SecondsPerFrame{ fps }
	, m_IsLooping{ isLooping }
{
	m_pTexture = new Texture{ path };
}

Sprite::~Sprite()
{
	delete m_pTexture;
	m_pTexture = nullptr;
}

#pragma endregion Init + end

#pragma region Getters

float Sprite::GetFrameHeight() const
{
	const int amountRows{ m_Frames / m_Cols };

	return m_pTexture->GetHeight() / amountRows;
}

float Sprite::GetFrameWidth() const
{
	return m_pTexture->GetWidth() / m_Cols;
}

#pragma endregion Getters

#pragma region Real time logic

void Sprite::Draw(const Vector2f& position, float scale, bool isFlipped) const
{
	glPushMatrix();
	{
		glScalef(scale, scale, 1.f);

		if (isFlipped)
		{
			glScalef(-1.f, 1.f, 1.f);

			glTranslatef(-GetFrameWidth(), 0.f, 0.f);

			glTranslatef(-position.x, position.y, 0.f);
		}
	
		else
		{
			glTranslatef(position.x, position.y, 0.f);
		}
		
		const int currentCol{ m_CurrentFrameIdx % m_Cols };

		const Rectf frameRect
		{
			currentCol * GetFrameWidth(),
			(m_CurrentFrameIdx - currentCol) * GetFrameHeight(),
			GetFrameWidth(),
			GetFrameHeight()
		};

		m_pTexture->Draw(Vector2f{ 0, 0 }, frameRect);
	}

	glPopMatrix();
}

void Sprite::Draw(const Vector2f& position, float width, float height) const
{
	glPushMatrix();
	{
		glTranslatef(position.x, position.y, 0.f);
		
		const int currentCol{ m_CurrentFrameIdx % m_Cols };

		const Rectf frameRect
		{
			currentCol * GetFrameWidth(),
			(m_CurrentFrameIdx - currentCol) * GetFrameHeight(),
			GetFrameWidth(),
			GetFrameHeight()
		};

		const Rectf drawRect
		{
			0,
			0,
			width,
			height
		};

		m_pTexture->Draw(drawRect, frameRect);
	}

	glPopMatrix();
}

void Sprite::Update(float deltaTime)
{
	m_AccumulatedSeconds += deltaTime;

	if (m_AccumulatedSeconds >= m_SecondsPerFrame)
	{
		m_AccumulatedSeconds -= m_SecondsPerFrame;

		++m_CurrentFrameIdx;

		if (m_CurrentFrameIdx >= m_Frames && m_IsLooping)
		{
			m_CurrentFrameIdx = 0;
		}
	}
}

#pragma endregion Real time logic

void Sprite::Reset()
{
	m_AccumulatedSeconds = 0.f;
	m_CurrentFrameIdx = 0;
}