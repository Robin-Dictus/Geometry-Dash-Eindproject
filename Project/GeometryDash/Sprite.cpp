#include "pch.h"
#include "Sprite.h"
#include <iostream>

#pragma region Init + end

Sprite::Sprite(const std::string& path, int cols, int frames, float fps, bool isLooping)
    : m_Cols{ cols }
    , m_Frames{ frames }
    , m_SecondsPerFrame{ fps }
    , m_IsLooping{ isLooping }
    , m_pTexture{ new Texture{ path } }
    , m_CurrentFrameIdx{ 0 }
    , m_AccumulatedSeconds{ 0.f }
{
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
    const int amountRows{ static_cast<int>(std::ceilf(1.f * m_Frames / m_Cols)) };
    return m_pTexture->GetHeight() / amountRows;
}

float Sprite::GetFrameWidth() const
{
    return m_pTexture->GetWidth() / m_Cols;
}

Rectf Sprite::GetSourceRect() const
{
    const int currentCol{ m_CurrentFrameIdx % m_Cols };
    const int currentRow{ m_CurrentFrameIdx / m_Cols };

    return Rectf
    {
        currentCol * GetFrameWidth(),
        currentRow * GetFrameHeight(),
        GetFrameWidth(),
        GetFrameHeight()
    };
}

#pragma endregion Getters

#pragma region Real time logic

void Sprite::Draw(const Vector2f& position, float scale, bool isFlipped) const
{
    glPushMatrix();
    {
        glTranslatef(position.x, position.y, 0.f);

        if (isFlipped)
        {
            glScalef(-1.f, 1.f, 1.f);
            glTranslatef(-GetFrameWidth() * scale, 0.f, 0.f);
        }

        const Rectf drawRect{ 0.f, 0.f, GetFrameWidth() * scale, GetFrameHeight() * scale };
        m_pTexture->Draw(drawRect, GetSourceRect());
    }
    glPopMatrix();
}

void Sprite::Draw(const Vector2f& position, float width, float height) const
{
    Draw(position, width, height, Color4f{ 1.f, 1.f, 1.f, 1.f });
}

void Sprite::Draw(const Vector2f& position, float width, float height, const Color4f& drawColor) const
{
    glPushMatrix();
    {
        glTranslatef(position.x, position.y, 0.f);

        const Rectf drawRect{ 0.f, 0.f, width, height };
        m_pTexture->Draw(drawRect, GetSourceRect(), drawColor);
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

        if (m_CurrentFrameIdx >= m_Frames)
        {
            if (m_IsLooping)
            {
                m_CurrentFrameIdx = 0;
            }
            else
            {
                m_CurrentFrameIdx = m_Frames - 1;
            }
        }
    }
}

#pragma endregion Real time logic

bool Sprite::IsCompleted() const
{
    return m_CurrentFrameIdx >= m_Frames - 1 && !m_IsLooping;
}

void Sprite::Reset()
{
    m_AccumulatedSeconds = 0.f;
    m_CurrentFrameIdx = 0;
}