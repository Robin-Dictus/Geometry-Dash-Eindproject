#include "pch.h"
#include "Teleportal.h"
#include "Texture.h"
#include "Player.h"
#include "Level.h"

Teleportal::Teleportal(const Vector2f& bluePosition, const Vector2f& orangePosition, Player* pPlayer, Texture* pTexture, float rotation, float rotationOrange)
    : Portal{ bluePosition, pPlayer, pTexture, rotation }
    , m_PositionBlue{ bluePosition }
    , m_PositionOrange{ orangePosition }
    , m_RotationBlue{ rotation }
    , m_RotationOrange{ rotationOrange }
{
    SetupParticleSystems();

    const float aspectRatio{ (m_pTexture->GetWidth() / 2.f) / m_pTexture->GetHeight() };
    const float cellSize{ Level::GetCellSize() * 1.1f };

    const Rectf rect
    {
        m_PositionBlue.x,
        m_PositionBlue.y,
        cellSize,
        cellSize / aspectRatio
    };

    SetRect(rect);
    SetBounds(GetBounds());
}

void Teleportal::SetupParticleSystems()
{
    const Vector2f  direction{ 1.f, 1.f };
    const Vector2f  directionOrange{ -1.f, 1.f };
    const Vector2f  startPos{ 0.f, 0.f }; // offset van deze positie
    const Color4f   colorBlue{ 0.f, 1.f, 1.f, 1.f };
    const Color4f   colorOrange{ 1.f, 0.66f, 0.f, 1.f };
    const float     duration{ 0.5f };
    const float     length{ 100.f };
    const float     frequency{ 40.f }; // particles / sec
    const int       angle{ 60 };
    const bool      reversed{ true };

    m_ParticleSystemBlue = SpreadParticleSystem
    {
        direction,
        startPos,
        colorBlue,
        duration,
        length,
        frequency,
        m_RotationBlue,
        angle,
        reversed
    };

    m_ParticleSystemOrange = SpreadParticleSystem
    {
        directionOrange,
        startPos,
        colorOrange,
        duration,
        length,
        frequency,
        m_RotationOrange,
        angle,
        false
    };

}

void Teleportal::Draw() const
{
    DrawPortal(Type::Blue);
    DrawPortal(Type::Orange);
}

void Teleportal::DrawPortal(Type type) const
{
    float rotation{ m_RotationBlue };
    Vector2f drawPosition{ m_PositionBlue };

    const int indexPortal{ static_cast<int>(type) };

    if (type == Type::Orange)
    {
        rotation = m_RotationOrange;
        drawPosition = m_PositionOrange;
    }

    glPushMatrix();
    {
        Rectf rect{ GetRect() };

        rect.left = drawPosition.x;
        rect.bottom = drawPosition.y;

        if (rotation == 180.f)
        {
            rect.bottom -= rect.height / 2;
        }

        glTranslatef(rect.left, rect.bottom, 0.f);
        glTranslatef(rect.width / 2.f, rect.height / 2.f, 0.f);

        if (type == Type::Orange)
        {
            m_ParticleSystemOrange.Draw();
        }
        else
        {
            m_ParticleSystemBlue.Draw();
        }

        glRotatef(rotation, 0.f, 0.f, 1.f);

        glTranslatef(-rect.width / 2.f, -rect.height / 2.f, 0.f);

        rect.left = 0.f;
        rect.bottom = 0.f;

        Rectf srcRect
        {
            (m_pTexture->GetWidth() / 2.f) * indexPortal,
            0.f,
            m_pTexture->GetWidth() / 2.f,
            m_pTexture->GetHeight()
        };

        m_pTexture->Draw(rect, srcRect);
    }
    glPopMatrix();
}

void Teleportal::Update(float deltaTime)
{
    Portal::Update(deltaTime);

    m_ParticleSystemBlue.Update(deltaTime);
    m_ParticleSystemOrange.Update(deltaTime);
}

void Teleportal::ExecuteEffect()
{
    if (m_pPlayer->IsGravityFlipped())
    {
        m_pPlayer->SetGravityFlipped(false);
    }

    m_pPlayer->SetPosition(m_PositionOrange);
}