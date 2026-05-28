#pragma once
#include "ParticleSystem.h"

class StraightParticleSystem : public ParticleSystem
{
public:
	explicit StraightParticleSystem() = default;
	explicit StraightParticleSystem(const Vector2f& direction, const Vector2f& startPos, const Color4f& color, float duration, float length, float frequency);
	virtual ~StraightParticleSystem() override = default;

private:
	void AddNewParticle() override;
};