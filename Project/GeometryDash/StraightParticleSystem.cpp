#include "pch.h"
#include "StraightParticleSystem.h"
#include "Level.h"

StraightParticleSystem::StraightParticleSystem(const Vector2f& direction, const Vector2f& startPos, const Color4f& color, float duration, float length, float frequency)
	: ParticleSystem(direction, startPos, color, duration, length, frequency)
{
}

void StraightParticleSystem::AddNewParticle()
{
	const float unit{ Level::GetCellSize() };

	const float maxAngle{ 90.f };

	if (GetDirection().Normalized().x < 0.5f)
	{
		const Vector2f newPosition{ GetRandomPosition(unit, 0.f) };

		const float angle{ (newPosition.x - GetStartPosition().x) / unit * maxAngle + (maxAngle / 2) };
		const float angleRad{ angle * (utils::g_Pi / 180.f) };

		GetParticles().push_back(Particle{ GetDirection(), newPosition, GetDuration(), GetColor(), GetLength() * (sinf(angleRad)) });
	}

	else
	{
		const Vector2f newPosition{ GetRandomPosition(0.f, unit) };

		const float angle{ (newPosition.y - GetStartPosition().y) / unit * maxAngle + (maxAngle / 2) };
		const float angleRad{ angle * (utils::g_Pi / 180.f) };
		
		GetParticles().push_back(Particle{ GetDirection(), newPosition, GetDuration(), GetColor(), GetLength() * (cosf(angleRad)) });
	}
}