#pragma once
#include "GameMode.h"
#include "Trail.h"
#include <vector>

class Wave final : public GameMode
{
public:
	explicit Wave(Input* pInput);

	void Update(float deltaTime) override;
	void Draw() const override;

	void ExecuteBehaviour(float deltaTime = 0.f) override;

	void Reset() override;
	void ClearTrail() override;
	void ResetTrail() override;

	void SetMini(bool mini) override;

private:
	Trail m_Trail{ 7.5f, Color4f{ 0.f, 1.f, 1.f, 1.f} };

	int m_VerticalMultiplier{ 1 };
	int m_Direction{ -1 };

	const float m_TrailThickness{ 25.f };

	void HandleRotation(float deltaTime) override;
	void HandleGravity(float deltaTime) override;
};