#pragma once
#include "Orb.h"
#include "Vector2f.h"

class Texture;

class JumpOrb : public Orb
{
public:
	JumpOrb(const Vector2f& position, float jumpPower);

	virtual void ExecuteEffect() override;

protected:
	float GetJumpPower() const;

private:
	float m_JumpPower{};
};