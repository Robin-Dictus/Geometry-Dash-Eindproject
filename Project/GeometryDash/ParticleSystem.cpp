#include "pch.h"
#include "ParticleSystem.h"

ParticleSystem::ParticleSystem(const Vector2f& direction, const Vector2f& startPos, const Color4f& color, float duration, float length, float frequency)
	: m_Direction{ direction }
	, m_StartPosition{ startPos }
	, m_Color{ color }
	, m_Duration{ duration }
	, m_Length{ length }
	, m_Frequency{ frequency }
{
	Play();
}

ParticleSystem::~ParticleSystem()
{
	
}

void ParticleSystem::Draw() const
{
	for (const Particle& particle : m_ParticleVector)
	{
		particle.Draw();
	}
}

void ParticleSystem::Update(float deltaTime)
{
	if (m_IsPlaying)
	{
		m_Timer += deltaTime;

		if (m_Timer >= 1 / m_Frequency)
		{
			m_Timer -= 1 / m_Frequency;

			AddNewParticle();
		}
	}

	for (int index{ static_cast<int>(m_ParticleVector.size()) - 1 }; index >= 0; --index)
	{
		Particle& particle{ m_ParticleVector[index] };

		particle.Update(deltaTime);

		if (!particle.IsVisible())
		{
			m_ParticleVector.erase(m_ParticleVector.begin() + index);
		}
	}
}

void ParticleSystem::ClearParticles()
{
	m_ParticleVector.clear();
}

Vector2f ParticleSystem::GetDirection() const
{
	return m_Direction;
}

Vector2f ParticleSystem::GetStartPosition() const
{
	return m_StartPosition;
}

Color4f ParticleSystem::GetColor() const
{
	return m_Color;
}

float ParticleSystem::GetDuration() const
{
	return m_Duration;
}

float ParticleSystem::GetLength() const
{
	return m_Length;
}

std::vector<Particle>& ParticleSystem::GetParticles()
{
	return m_ParticleVector;
}

std::vector<Particle> ParticleSystem::GetAllParticles() const
{
	return m_ParticleVector;
}

void ParticleSystem::AddNewParticle()
{
	m_ParticleVector.push_back(Particle{ m_Direction, m_StartPosition, m_Duration, m_Color, m_Length });
}

Vector2f ParticleSystem::GetRandomPosition(float xOffset, float yOffset)
{
	const int offsetX{ static_cast<int>(xOffset) };
	const int offsetY{ static_cast<int>(yOffset) };

	const float newPosX{ (rand() % (offsetX + 1)) - 1 + m_StartPosition.x };
	const float newPosY{ (rand() % (offsetY + 1)) - 1 + m_StartPosition.y };

	return Vector2f{ newPosX, newPosY };
}

void ParticleSystem::SetStartPosition(const Vector2f& startPos)
{
	m_StartPosition = startPos;
}

void ParticleSystem::SetColor(const Color4f& color)
{
	m_Color = color;
}

void ParticleSystem::Play()
{
	m_IsPlaying = true;
}

void ParticleSystem::Pause()
{
	m_IsPlaying = false;
}