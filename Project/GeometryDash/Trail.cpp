#include "pch.h"
#include "Trail.h"
#include "utils.h"
#include <iostream>

Trail::Trail(float thickness, const Color4f& color)
    : m_Thickness{ thickness }
    , m_Color{ color }
{
}

void Trail::Update(float velocity)
{
    m_CurrentLineStart.x -= velocity;

    for (Line& line : m_PastTrailLines)
    {
        line.start.x -= velocity;
        line.end.x -= velocity;
    }

    if (!m_PastTrailLines.empty() && m_PastTrailLines.front().end.x < 0.f)
    {
        m_PastTrailLines.erase(m_PastTrailLines.begin());
    }
}

void Trail::Draw(const Vector2f& position) const
{
    utils::SetColor(Color4f{ 1.f, 1.f, 0.f, 1.f });

    for (const Line& line : m_PastTrailLines)
    {
        utils::DrawLine(line.start, line.end, m_Thickness / (line.start.Distance(position) / 100.f));
    }

    utils::DrawLine(m_CurrentLineStart, position, m_Thickness / (m_CurrentLineStart.Distance(position) / 100.f));
}

void Trail::StartNewSegment(const Vector2f& position)
{
    const Line finishedLine{ m_CurrentLineStart, position };
    m_PastTrailLines.push_back(finishedLine);

    m_CurrentLineStart = position;
}

void Trail::ClearTrail(const Vector2f& position)
{
    m_CurrentLineStart = position;
}