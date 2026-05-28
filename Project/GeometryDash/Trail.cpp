#include "pch.h"
#include "Trail.h"
#include "utils.h"
#include "Camera.h"
#include <iostream>

Trail::Trail(float thickness, const Color4f& color)
    : m_Thickness{ thickness }
    , m_Color{ color }
{
}

void Trail::Update(float velocity)
{
}

void Trail::Draw(const Vector2f& position, bool scaleDown) const
{
    DrawPastLines(position, scaleDown);

    DrawOpacityLines(position, scaleDown);
}

void Trail::DrawPastLines(const Vector2f& position, bool scaleDown) const
{
    for (const Line& line : m_PastTrailLines)
    {
        if (scaleDown)
        {
            const float maxDistance{ 250.f };

            const float distance{ position.x - line.start.x };

            const float opacity{ 1 - (distance / maxDistance) };

            utils::SetColor(Color4f{ m_Color.r, m_Color.g, m_Color.b, opacity });

            if (opacity > 0.1f)
            {
                utils::DrawLine(line.start, line.end, m_Thickness * opacity);
            }
        }

        else
        {
            utils::SetColor(m_Color);

            utils::DrawLine(line.start, line.end, m_Thickness);
        }
    }
}

void Trail::DrawOpacityLines(const Vector2f& position, bool scaleDown) const
{
    if (scaleDown)
    {
        const float maxDistance{ 250.f };

        const float distance{ position.x - m_CurrentLineStart.x };

        const float opacity{ 1 - (distance / maxDistance) };

        utils::SetColor(Color4f{ m_Color.r, m_Color.g, m_Color.b, opacity });
        utils::DrawLine(m_CurrentLineStart, position, m_Thickness * opacity);
    }

    else
    {
        utils::SetColor(m_Color);
        utils::DrawLine(m_CurrentLineStart, position, m_Thickness);
    }
}

void Trail::Clear()
{
    m_PastTrailLines.clear();
}

void Trail::StartNewSegment(const Vector2f& position)
{
    const Line finishedLine{ m_CurrentLineStart, position };
    m_PastTrailLines.push_back(finishedLine);

    m_CurrentLineStart = position;
}

void Trail::Reset(const Vector2f& position)
{
    m_CurrentLineStart = position;
}