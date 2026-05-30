#include "pch.h"
#include "Platform.h"
#include "Level.h"
#include "Player.h"
#include "Camera.h"
#include "GameMode.h"
#include "ForegroundColor.h"
#include <iostream>

Platform::Platform(int columns, int rows, const Vector2f& position)
    : Platform(new Grid{ columns, rows }, position)
{
}

Platform::Platform(int columns, int rows, const Vector2f& position, Texture* tiles, bool isObstacle, ForegroundColor* fgColor, int id)
    : Platform(new Grid{ columns, rows, tiles }, position)
{
    m_Id = id;
    m_IsObstacle = isObstacle;
    m_FgColor = fgColor;
}

Platform::Platform(Grid* grid, const Vector2f& position)
    : Platform(grid)
{
    m_Position = new Vector2f{ position.x, position.y };
    m_StartPosition = *m_Position;
    
    m_OffsetToCamX = m_Position->x - Camera::m_POSITION.x;
    m_OffsetToCamY = m_Position->y - Camera::m_POSITION.y;

    CreateRect();
}

Platform::Platform(Grid* grid)
    : m_pGrid{ grid }
{
}

Platform::~Platform()
{
    delete m_Position;
    delete m_pGrid;
}

#pragma region Getters

Grid* Platform::GetGrid() const
{
    return m_pGrid;
}

Vector2f Platform::GetPosition() const
{
    return *m_Position;
}

Vector2f* Platform::GetPositionPtr()
{
    return m_Position;
}

Rectf Platform::GetRect() const
{
    return m_Rect;
}

bool Platform::IsObstacle() const
{
    return m_IsObstacle;
}

int Platform::GetID() const
{
    return m_Id;
}

#pragma endregion Getters

#pragma region Setters

void Platform::SetPosition(Vector2f& position)
{
    m_Position = &position;
    m_OffsetToCamX = m_Position->x - Camera::m_POSITION.x;
}

void Platform::CreateRect()
{
    float cellSize{ Level::GetCellSize() };
    m_Rect.left = m_Position->x;
    m_Rect.bottom = m_Position->y;
    m_Rect.width = m_pGrid->GetAmountColumns() * cellSize;
    m_Rect.height = m_pGrid->GetAmountRows() * cellSize;

    m_Vertices.clear();
    m_Vertices.push_back(Vector2f{ m_Rect.left, m_Rect.bottom });
    m_Vertices.push_back(Vector2f{ m_Rect.left, m_Rect.bottom + m_Rect.height });
    m_Vertices.push_back(Vector2f{ m_Rect.left + m_Rect.width, m_Rect.bottom + m_Rect.height });
    m_Vertices.push_back(Vector2f{ m_Rect.left + m_Rect.width, m_Rect.bottom });
}

void Platform::SetActive(bool active)
{
    m_IsActive = active;
}

#pragma endregion Setters

#pragma region Collision Detection

Vector2f Platform::DetectPlayerCollision(Level* level)
{
    if (!m_IsActive)
    {
        return Vector2f{ 0.f, 0.f };
    }

    Player* pPlayer{ level->GetPlayer() };
    
    float upCollisionY{};
    float downCollisionY{};

    bool hitUp{ DetectPlayerUpCollision(pPlayer, upCollisionY) };
    bool hitDown{ DetectPlayerDownCollision(pPlayer, downCollisionY) };

    if (utils::IsOverlapping(m_Vertices, pPlayer->GetShape()) && m_IsObstacle)
    {
        level->KillPlayer();
        return Vector2f{ 0.f, 0.f };
    }

    if (DetectPlayerSideCollision(level, pPlayer))
    {
        return Vector2f{ 1.f, 0.f };
    }

    if (hitUp)
    {
        if (pPlayer->IsGravityFlipped())
        {
            pPlayer->SetCollisionPosition(upCollisionY);
            return Vector2f{ 0.f, -1.f };
        }

        return Vector2f{ 0.f, 1.f };
    }

    if (hitDown)
    {
        if (!pPlayer->IsGravityFlipped())
        {
            pPlayer->SetCollisionPosition(downCollisionY);
            return Vector2f{ 0.f, -1.f };
        }
        return Vector2f{ 0.f, 1.f };
    }

    return Vector2f{ 0.f, 0.f };
}

bool Platform::DetectPlayerVerticalCollision(Player* player, int direction, float& outCollisionY)
{
    if (!m_IsActive)
    {
        return false;
    }

    utils::HitInfo hit{};
    const Vector2f startPos{ player->GetShape().center };

    Rectf rect
    {
        startPos.x - player->GetShape().radius,
        startPos.y + player->GetShape().radius * direction,
        player->GetShape().radius * 2,
        2.f
    };

    if (direction > 0)
    {
        rect.bottom += 2;
    }

    if (utils::IsOverlapping(GetRect(), rect))
    {
        const float differenceY{ GetRect().bottom - rect.bottom };

        if (direction < 0)
        {
            outCollisionY = GetRect().bottom + GetRect().height;
        }

        else
        {
            outCollisionY = GetRect().bottom;
        }

        return differenceY < 0.f;
    }

    return false;
}

bool Platform::DetectPlayerDownCollision(Player* player, float& collision)
{
    return DetectPlayerVerticalCollision(player, -1, collision);
}

bool Platform::DetectPlayerUpCollision(Player* player, float& collision)
{
    return DetectPlayerVerticalCollision(player, 1, collision);
}

bool Platform::DetectPlayerSideCollision(Level* pLevel, Player* pPlayer)
{
    utils::HitInfo hit{};
    const float radius{ pPlayer->GetShape().radius };
    const Vector2f startPos{ pPlayer->GetShape().center };

    const float sideCheckOffset{ 2.f };
    Vector2f endPos{ startPos + Vector2f{ radius + 1.f, 0.f } };

    Vector2f rayStart{ startPos.x, startPos.y + sideCheckOffset };

    if (utils::Raycast(m_Vertices, rayStart, endPos, hit))
    {
        if (std::abs(hit.normal.x) > 0.5f)
        {
            pLevel->KillPlayer();
            return true;
        }
    }

    return false;
}

#pragma endregion Collision Detection

#pragma region Running logic

void Platform::Draw() const
{
    m_pGrid->Draw(*m_Position, m_FgColor->GetDrawColor());
}

void Platform::Update()
{
    if (std::abs(m_Rect.left - m_Position->x) > 0.1f
        || std::abs(m_Rect.bottom - m_Position->y) > 0.1f)
    {
        CreateRect();
    }
}

void Platform::Reset()
{
    m_Position->x = m_StartPosition.x;
    m_Position->y = m_StartPosition.y;
}

#pragma endregion Running logic