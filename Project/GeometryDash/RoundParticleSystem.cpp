#include "pch.h"
#include "RoundParticleSystem.h"
#include "Level.h"
#include "Camera.h"

RoundParticleSystem::RoundParticleSystem(const Vector2f& direction, const Vector2f& startPos, const Color4f& color, float duration, float length, float frequency)
	: ParticleSystem(direction, startPos, color, duration, length, frequency)
{
}

void RoundParticleSystem::AddNewParticle()
{
    const float randomAngle{ (rand() % 360) * (utils::g_Pi / 180.f) };

    const float randomCosine{ cosf(randomAngle) };
    const float randomSine{ sinf(randomAngle) };

    const Vector2f randomDirection{ randomCosine, randomSine };

    const Vector2f reversedPosition{ GetStartPosition() + (randomDirection.Normalized() * GetLength()) };

	GetParticles().push_back(Particle{ (randomDirection * -1).Normalized(), reversedPosition, GetDuration(), GetColor(), GetLength() });
}