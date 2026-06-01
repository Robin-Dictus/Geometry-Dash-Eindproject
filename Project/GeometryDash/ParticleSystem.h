#pragma once
#include "Particle.h"
#include <vector>

class ParticleSystem
{
public:
	explicit ParticleSystem() = default;
	explicit ParticleSystem(const Vector2f& direction, const Vector2f& startPos, const Color4f& color, float duration, float length, float frequency);
	explicit ParticleSystem(const ParticleSystem&) = default;
	explicit ParticleSystem(ParticleSystem&&) = default;
	
	ParticleSystem& operator=(const ParticleSystem&) = default;
	ParticleSystem& operator=(ParticleSystem&&) = default;
	
	virtual ~ParticleSystem();

	virtual void Draw() const;
	virtual void Update(float deltaTime);

	void ClearParticles();

	void SetStartPosition(const Vector2f& startPos);
	void SetColor(const Color4f& color);

	void Play();
	void Pause();

protected:
	Vector2f GetDirection() const;
	Vector2f GetStartPosition() const;
	Color4f GetColor() const;
	float GetDuration() const;
	float GetLength() const;

	std::vector<Particle>& GetParticles();
	std::vector<Particle> GetAllParticles() const;

	virtual void AddNewParticle();
	Vector2f GetRandomPosition(float xOffset, float yOffset);

private:
	std::vector<Particle> m_ParticleVector{};
	Vector2f m_Direction{};
	Vector2f m_StartPosition{};

	Color4f m_Color{};

	float m_Duration{};
	float m_Length{};

	float m_Frequency{};
	float m_Timer{};

	bool m_IsPlaying{};
};