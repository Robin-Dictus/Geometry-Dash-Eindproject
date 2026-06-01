#pragma once
#include "Orb.h"
#include "Vector2f.h"

class Texture;

class JumpOrb : public Orb
{
public:
	explicit JumpOrb(const Vector2f& position, Level* pLevel, Texture* pTexture);

	virtual void ExecuteEffect() override;

protected:
	void SetTargetHeight(float power, float spiderPower, float robotPower);

	float GetJumpPower() const;

private:
	float m_JumpPower{};
	float m_JumpPowerCube{};
	float m_JumpPowerSpider{};
	float m_JumpPowerRobot{};

};