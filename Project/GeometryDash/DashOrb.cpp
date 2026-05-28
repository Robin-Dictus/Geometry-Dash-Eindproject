#include "pch.h"
#include "DashOrb.h"
#include "Player.h"
#include "GameMode.h"
#include "Level.h"
#include "Sprite.h"
#include <iostream>

DashOrb::DashOrb(const Vector2f& position, Texture* texture, Level* pLevel, Sprite* animation)
    : Orb(position, texture)
{
    m_pPlayer = pLevel->GetPlayer();
    m_pDashingAnimation = animation;
    SetLevel(pLevel);

    const Color4f green{ 0.f, 1.f, 0.f, 1.f };
    GetParticleSystem().SetColor(green);
}

DashOrb& DashOrb::operator=(DashOrb& other)
{
    return other;
}

void DashOrb::Update(float deltaTime)
{
    UpdateRotation(deltaTime);
    GetParticleSystem().Update(deltaTime);
    HandleInput();

    Player* pPlayer{ GetLevel()->GetPlayer() };

    if (!pPlayer->IsAlive())
    {
        m_IsDashing = false;
    }

    if (!pPlayer->IsHavingOrbEffect() || !pPlayer->IsAlive())
    {
        ResetDashing();
    }

    if (m_IsDashing && pPlayer->IsHavingOrbEffect())
    {
        m_pDashingAnimation->Update(deltaTime);
        ExecuteEffect();
    }
}

void DashOrb::Draw() const
{
    glPushMatrix();
    {
        DrawParticles();
    }
    glPopMatrix();

    DrawOrb();
    DrawDashAnimation();
}

void DashOrb::DrawOrb() const
{
    glPushMatrix();
    {
        glTranslatef(GetPosition().x, GetPosition().y, 0.f);

        const Rectf drawRect
        {
            0.f,
            0.f,
            Level::GetCellSize(),
            Level::GetCellSize()
        };

        GetTexture()->Draw(drawRect);
    }

    glPopMatrix();

}

void DashOrb::DrawDashAnimation() const
{

    glPushMatrix();
    {
        if (m_IsDashing)
        {
            const Vector2f playerPosition{ m_pPlayer->GetCurrentGameMode()->GetPosition() };

            glTranslatef(playerPosition.x, playerPosition.y, 0.f);

            const float width{ 187.f };
            const float height{ 97.f };

            const float radius{ m_pPlayer->GetShape().radius };

            const float horOffset{ -165.f + radius };
            const float verOffset{ -radius - 25.f };

            const Color4f dashColor{ 0.f, 1.f, 1.f, 1.f };

            const Vector2f position{ horOffset, verOffset };

            m_pDashingAnimation->Draw(position, width, height, dashColor);
        }
    }

    glPopMatrix();
}

void DashOrb::ExecuteEffect()
{
    m_pPlayer->SetVelocity(m_pPlayer->GetSpeed(), 0.f);
    m_pPlayer->SetPosition(Vector2f{ m_pPlayer->GetCurrentGameMode()->GetPosition().x, m_DashYposition });
}

void DashOrb::HandleInput()
{
    const Vector2f position{ GetPosition() };
    const float radius{ Level::GetCellSize() / 2 };

    const Circlef shape
    {
        position.x + radius,
        position.y + radius,
        radius
    };

    const bool isOverlapping{ utils::IsOverlapping(m_pPlayer->GetShape(), shape) };
    const bool isButtonDown{ m_pPlayer->IsHoldingJumpKey() };

    if (isOverlapping && isButtonDown)
    {
        m_DashYposition = m_pPlayer->GetCurrentGameMode()->GetPosition().y;
        m_pPlayer->SetGrounded(false);
        m_pPlayer->SetHavingOrbEffect(true);
        m_IsDashing = true;
        m_pPlayer->ResetJumpKeyPressed();
    }

    if (m_pPlayer->ReleasedJumpKey())
    {
        ResetDashing();
    }
}

Player* DashOrb::GetPlayer() const
{
    return m_pPlayer;
}

void DashOrb::ResetDashing()
{
    m_IsDashing = false;
    m_pPlayer->SetHavingOrbEffect(false);
}

bool DashOrb::IsDashing() const
{
    return m_IsDashing;
}