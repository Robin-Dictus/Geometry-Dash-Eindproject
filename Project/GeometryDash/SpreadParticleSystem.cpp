#include "pch.h"
#include "SpreadParticleSystem.h"

SpreadParticleSystem::SpreadParticleSystem(const Vector2f& direction, const Vector2f& startPos, const Color4f& color, float duration, float length, float frequency, float rotation, int maxAngle, bool reversed)
	: ParticleSystem(direction, startPos, color, duration, length, frequency)
{
	m_Rotation = rotation;
	m_MaxAngle = maxAngle;
	m_Reversed = reversed;
}

void SpreadParticleSystem::AddNewParticle()
{
	const float toRad{ utils::g_Pi / 180.f };

	const int angle{ m_MaxAngle * 2 };

	const float randomCosineAngle{ (rand() % angle - m_MaxAngle) * toRad };
	const float randomSineAngle{ (rand() % angle - m_MaxAngle) * toRad };

	const float randomCosine{ cosf(randomCosineAngle + m_Rotation * toRad) };
	const float randomSine{ sinf(randomSineAngle + m_Rotation * toRad) };
	
	const Vector2f randomDirection{ -randomCosine, -randomSine };

	if (m_Reversed)
	{
		const Vector2f reversedPosition{ GetStartPosition() + (randomDirection.Normalized() * GetLength()) };

		GetParticles().push_back(Particle{ (randomDirection * -1).Normalized(), reversedPosition, GetDuration(), GetColor(), GetLength(), true });
	}

	else
	{
		GetParticles().push_back(Particle{ randomDirection.Normalized(), GetStartPosition(), GetDuration(), GetColor(), GetLength() });
	}
}