#include "pch.h"
#include "Portal.h"
#include "Texture.h"
#include "Player.h"
#include "Level.h"
#include "utils.h"

Portal::Portal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation)
	: m_Position{ position }
	, m_pPlayer{ pPlayer }
	, m_pTexture{ pTexture }
	, m_Rotation{ rotation }
{
    m_Rect.left = m_Position.x;
    m_Rect.bottom = m_Position.y;

    const float aspectRatio{ m_pTexture->GetWidth() / m_pTexture->GetHeight() };
    const float targetHeight{ Level::GetCellSize() * 3.f };

    m_Rect.width = targetHeight * aspectRatio;
    m_Rect.height = targetHeight;

    m_Bounds = GetBounds();

    const Vector2f  direction{ 1.f, 1.f };
    const Vector2f  startPos{ 0.f, 0.f }; // offset van deze positie
    const Color4f   color{ 1.f, 1.f, 1.f, 1.f };
    const float     duration{ 0.5f };
    const float     length{ 2.f }; // tiles
    const float     frequency{ 60.f }; // particles / sec
    const int       angle{ 60 };
    const bool      reversed{ true };

    m_ParticleSystem = SpreadParticleSystem{ direction, startPos, color, duration, length * Level::GetCellSize(), frequency, m_Rotation, angle, reversed};
}

void Portal::Update(float deltaTime)
{
    if (utils::IsOverlapping(m_Bounds, m_pPlayer->GetShape()))
    {
        m_pPlayer->SetHavingOrbEffect(false);
        ExecuteEffect();
    }

    m_ParticleSystem.Update(deltaTime);
}

void Portal::Draw() const
{
    glPushMatrix();
    {
        const Rectf rect{ GetRect() };

        const float centerX{ rect.left + rect.width / 2.f };
        const float centerY{ rect.bottom + rect.height / 2.f };

        glTranslatef(centerX, centerY, 0.f);
        m_ParticleSystem.Draw();

        glRotatef(m_Rotation, 0.f, 0.f, 1.f);

        const Rectf drawRect
        {
            -rect.width / 2.f,
            -rect.height / 2.f,
            rect.width,
            rect.height
        };

        m_pTexture->Draw(drawRect);
    }
    glPopMatrix();
}

SpreadParticleSystem& Portal::GetParticleSystem()
{
    return m_ParticleSystem;
}

void Portal::SetRect(const Rectf& rect)
{
    m_Rect = rect;
}

void Portal::SetBounds(const std::vector<Vector2f>& bounds)
{
    m_Bounds = bounds;
}

Rectf Portal::GetRect() const
{
    return m_Rect;
}

float Portal::GetRotation() const
{
    return m_Rotation;
}

std::vector<Vector2f> Portal::GetBounds() const
{
    std::vector<Vector2f> bounds{};

    const float theta{ m_Rotation * (utils::g_Pi / 180.f) };
    const float cosine{ cosf(theta) };
    const float sine{ sinf(theta) };

    const float width{ m_Rect.width };
    const float height{ m_Rect.height };

    float centerX{ m_Rect.left + width / 2.f };
    float centerY{ m_Rect.bottom + height / 2.f };

    const Vector2f localCorners[4]
    {
        Vector2f{-width / 2.f,  height / 2.f},
        Vector2f{ width / 2.f,  height / 2.f},
        Vector2f{ width / 2.f, -height / 2.f},
        Vector2f{-width / 2.f, -height / 2.f} 
    };

    for (int i{ 0 }; i < 4; ++i)
    {
        const float rx{ localCorners[i].x * cosine - localCorners[i].y * sine };
        const float ry{ localCorners[i].x * sine + localCorners[i].y * cosine };
        bounds.push_back(Vector2f{ centerX + rx, centerY + ry });
    }

    return bounds;
}