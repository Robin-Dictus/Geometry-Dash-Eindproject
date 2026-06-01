#pragma once
#include "ParticleSystem.h"

class SpreadParticleSystem final : public ParticleSystem
{
public:
	explicit SpreadParticleSystem() = default;
	explicit SpreadParticleSystem(const Vector2f& direction, const Vector2f& startPos, const Color4f& color, float duration, float length, float frequency, float rotation, int maxAngle = 60, bool reversed = false);
	explicit SpreadParticleSystem(const SpreadParticleSystem&) = default;
	explicit SpreadParticleSystem(SpreadParticleSystem&&) = default;

	SpreadParticleSystem& operator=(const SpreadParticleSystem&) = default;
	SpreadParticleSystem& operator=(SpreadParticleSystem&&) = default;

	virtual ~SpreadParticleSystem() override = default;

private:
	int m_MaxAngle{};
	float m_Rotation{};
	bool m_Reversed{};

	void AddNewParticle() override;
};