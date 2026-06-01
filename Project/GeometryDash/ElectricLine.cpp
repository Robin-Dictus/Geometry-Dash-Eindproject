#include "pch.h"
#include "ElectricLine.h"
#include "Player.h"
#include "Level.h"
#include "HSV3f.h"

ElectricLine::ElectricLine(const Vector2f& firstPosition, const Vector2f& secondPosition)
	: Obstacle(firstPosition, "", -1)
	, m_FirstPointPos{ firstPosition }
	, m_SecondPointPos{ secondPosition }
	, m_ElectricityThickness{ 4.f * Level::GetCellSize() / 50.f }
{
}

bool ElectricLine::IsColliding(Player* player) const
{
	const Circlef playerShape{ player->GetShape() };

	return utils::IsOverlapping({ m_FirstPointPos, m_SecondPointPos }, playerShape);
}

void ElectricLine::Draw() const
{
	glPushMatrix();
	{
		const Vector2f firstPoint{ m_FirstPointPos };
		const Vector2f secondPoint{ m_SecondPointPos };
		
		Color4f drawColor{ Color4f{ 1.f, 0.66f, 0.f, 1.f } };
		Color4f drawColorGlow{ drawColor };

		HSV3f drawColorHsv{ HSV3f::ColorToHsv(drawColor) };
		HSV3f drawColorHsvGlow{ HSV3f::ColorToHsv(drawColor) };

		drawColorHsvGlow.saturation *= 2.f;
		drawColorHsvGlow.value *= 0.8f;

		drawColorGlow = drawColorHsvGlow.HsvToColor();

		drawColorGlow.a = 0.75f;

		DrawElectricityGlow(drawColorGlow);

		drawColorHsv.saturation *= 2.f;
		drawColorHsv.value *= 3.f;

		DrawElectricity(drawColorHsv.HsvToColor(), m_ElectricityThickness);

		const float pointRadius{ 10.f };

		utils::SetColor(drawColorGlow);

		utils::FillEllipse(firstPoint,	pointRadius * 1.25f, pointRadius * 1.25f);
		utils::FillEllipse(secondPoint, pointRadius * 1.25f, pointRadius * 1.25f);

		utils::SetColor(drawColor);

		utils::FillEllipse(firstPoint, pointRadius, pointRadius);
		utils::FillEllipse(secondPoint, pointRadius, pointRadius);
	}
	glPopMatrix();
}

void ElectricLine::Update(float deltaTime)
{
	m_NewGenTimer += deltaTime;

	if (m_NewGenTimer >= m_NewGenDelay)
	{
		m_NewGenTimer -= m_NewGenDelay;

		GenerateNewVertices();
	}
}

Rectf ElectricLine::GetRect() const
{
	const Vector2f distance{ m_SecondPointPos - m_FirstPointPos };

	const Rectf rect
	{
		m_FirstPointPos.x,
		std::min(m_FirstPointPos.y, m_SecondPointPos.y),
		distance.x,
		std::abs(distance.y)
	};

	return rect;
}

void ElectricLine::GenerateNewVertices()
{
	m_FirstPointIsUpward = !m_FirstPointIsUpward;
	m_Vertices.clear();

	m_Vertices.push_back(m_FirstPointPos);

	const Vector2f lineDirection{ Vector2f{ m_SecondPointPos - m_FirstPointPos } };

	const Vector2f firstPointUp{ Vector2f{ -lineDirection.y, lineDirection.x }.Normalized() };

	const float distancePerLine{ 15.f };

	const int amountSteps{ static_cast<int>(floorf(lineDirection.Length() / distancePerLine)) };

	for (int iterator{ 1 }; iterator < amountSteps; ++iterator)
	{
		Vector2f newPoint
		{
			m_FirstPointPos + lineDirection 
			/ static_cast<float>(amountSteps) 
			* static_cast<float>(iterator) 
		};
		
		const int minDirectionDifference{ 3 };
		const int maxDirectionDifference{ 16 };

		const int randomDirection{ rand() % (maxDirectionDifference - minDirectionDifference) + minDirectionDifference };

		if (m_FirstPointIsUpward)
		{
			newPoint += firstPointUp * static_cast<float>((iterator % 2 == 0 ? -randomDirection : randomDirection));
		}

		else
		{
			newPoint -= firstPointUp * static_cast<float>((iterator % 2 == 0 ? -randomDirection : randomDirection));
		}

		m_Vertices.push_back(newPoint);
	}

	m_Vertices.push_back(m_SecondPointPos);
}

void ElectricLine::DrawElectricity(const Color4f& color, float thickness) const
{
	utils::SetColor(color);

	for (int index{ 0 }; index < m_Vertices.size(); ++index)
	{
		if (index < m_Vertices.size() - 1)
		{
			utils::DrawLine(m_Vertices[index], m_Vertices[index + 1], thickness);
		}
	}
}

void ElectricLine::DrawElectricityGlow(const Color4f& color) const
{
	DrawElectricity(color, m_ElectricityThickness * 4.f);
}