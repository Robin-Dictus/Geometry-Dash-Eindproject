#include "pch.h"
#include "Platform.h"
#include "Level.h"
#include "Player.h"
#include "Camera.h"
#include <iostream>

Platform::Platform(int columns, int rows, const Vector2f& position = {})
    : Platform(new Grid{ columns, rows }, position)
{
}

Platform::Platform(int columns, int rows, const Vector2f& position, Texture* tiles)
    : Platform(new Grid{ columns, rows, tiles }, position)
{
}

Platform::Platform(Grid* grid, const Vector2f& position)
    : Platform(grid)
{
    m_Position = position;

    m_OffsetToCamX = m_Position.x - Camera::m_POSITION.x;
    m_OffsetToCamY = m_Position.y - Camera::m_POSITION.y;

    CreateRect();
}

Platform::Platform(Grid* grid)
    : m_pGrid{ grid }
{
}

Platform::~Platform()
{
    delete m_pGrid;
}

#pragma region Getters

Grid* Platform::GetGrid() const
{
    return m_pGrid;
}

Vector2f Platform::GetPosition() const
{
    return m_Position;
}

#pragma endregion Getters

#pragma region Setters

void Platform::SetPosition(const Vector2f& position)
{
    m_Position = position;
    m_OffsetToCamX = m_Position.x - Camera::m_POSITION.x;
}

#pragma endregion Setters

void Platform::CreateRect()
{
    int rows{ m_pGrid->GetAmountRows() };
    int cols{ m_pGrid->GetAmountColumns() };

    m_Rect.left = m_Position.x;
    m_Rect.bottom = m_Position.y;

    m_Rect.width = cols * Level::GetCellSize();
    m_Rect.height = rows * Level::GetCellSize();
}

void Platform::SetActive(bool active)
{
    m_IsActive = active;
}

Vector2f Platform::DetectPlayerCollision(Level* level)
{
    Player* player{ level->GetPlayer() };
    
    if (DetectPlayerDownCollision(player))
    {
        if (player->IsGravityFlipped())
        {
            return Vector2f{ 0.f, 1.f };
        }

        return Vector2f{ 0.f, -1.f };
    }

    if (DetectPlayerUpCollision(player))
    {
        if (player->IsGravityFlipped())
        {
            return Vector2f{ 0.f, -1.f };
        }

        return Vector2f{ 0.f, 1.f };
    }
    
    if (DetectPlayerSideCollision(level, player))
    {
        return Vector2f{ 1.f, 0.f };
    }

    return Vector2f{ 0.f, 0.f };
}

bool Platform::DetectPlayerVerticalCollision(Player* player, int direction)
{
    if (!m_IsActive)
    {
        return false;
    }

    utils::HitInfo hit{};

    const Vector2f startPos{ player->GetShape().center };
    Vector2f endPos{ startPos + Vector2f{ 0.f, (player->GetShape().radius + 2.f) * direction } };

    std::vector<Vector2f> vertices
    {
        Vector2f{ m_Rect.left, m_Rect.bottom },
        Vector2f{ m_Rect.left, m_Rect.bottom + m_Rect.height },
        Vector2f{ m_Rect.left + m_Rect.width, m_Rect.bottom + m_Rect.height },
        Vector2f{ m_Rect.left + m_Rect.width, m_Rect.bottom },
    };

    if (utils::Raycast(vertices, startPos, endPos, hit))
    {
        std::cout << hit.normal.y << "\n";

        if (std::abs(hit.normal.y) > 0.5f)
        {
            const float posX{ m_Position.x };
            const Vector2f posNormal{ m_Position.Normalized() };

            player->SetCollisionPosition(hit.intersectPoint.y);

            return true;
        }
    }

    else
    {
        player->SetCollisionPosition(0.f);
    }

    return false;
}

bool Platform::DetectPlayerDownCollision(Player* player)
{

    return DetectPlayerVerticalCollision(player, -1);
}

bool Platform::DetectPlayerUpCollision(Player* player)
{
    return DetectPlayerVerticalCollision(player, 1);
}

bool Platform::DetectPlayerSideCollision(Level* level, Player* player)
{
    utils::HitInfo hit{};

    const Vector2f startPos{ player->GetShape().center };
    Vector2f endPos{ startPos + Vector2f{ player->GetShape().radius + 2.f, 0.f } };
    
    std::vector<Vector2f> vertices
    {
        Vector2f{ m_Rect.left, m_Rect.bottom },
        Vector2f{ m_Rect.left, m_Rect.bottom + m_Rect.height },
        Vector2f{ m_Rect.left + m_Rect.width, m_Rect.bottom + m_Rect.height },
        Vector2f{ m_Rect.left + m_Rect.width, m_Rect.bottom },
    };

    if (utils::Raycast(vertices, startPos, endPos, hit))
    {
        if (hit.normal.x < -0.5f)
        {
            level->Reset();

            return true;
        }
    }

    return false;
}

void Platform::Draw() const
{
    utils::SetColor(Color4f{ 0.f, 1.f, 0.f, 1.f });

    std::vector<Vector2f> vertices
    {
        Vector2f{ m_Rect.left, m_Rect.bottom },
        Vector2f{ m_Rect.left, m_Rect.bottom + m_Rect.height },
        Vector2f{ m_Rect.left + m_Rect.width, m_Rect.bottom + m_Rect.height },
        Vector2f{ m_Rect.left + m_Rect.width, m_Rect.bottom },
    };

    utils::DrawPolygon(vertices);

    m_pGrid->Draw(m_Position);

    //utils::DrawRect(m_Rect);
}

void Platform::Update(Level* level)
{
    m_Position.x = Camera::m_POSITION.x + m_OffsetToCamX;
    m_Position.y = Camera::m_POSITION.y + m_OffsetToCamY;

    m_Rect.left = m_Position.x;
    m_Rect.bottom = m_Position.y;
}

#pragma region Selection sort

int Platform::FindSmallestIndex(const std::vector<int>& array)
{
    int smallestIndex{ 0 };
    int smallest{ 999 };

    for (int index{ 0 }; index < array.size(); ++index)
    {
        if (array[index] < smallest)
        {
            smallestIndex = index;
            smallest = array[index];
        }
    }

    return smallestIndex;
}

#pragma endregion Selection sort