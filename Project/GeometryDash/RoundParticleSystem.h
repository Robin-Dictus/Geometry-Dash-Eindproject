#pragma once
#include "ParticleSystem.h"

class RoundParticleSystem final : public ParticleSystem
{
public:
	explicit RoundParticleSystem() = default;
	explicit RoundParticleSystem(const Vector2f& direction, const Vector2f& startPos, const Color4f& color, float duration, float length, float frequency);
	virtual ~RoundParticleSystem() override = default;

private:
	void AddNewParticle() override;
};