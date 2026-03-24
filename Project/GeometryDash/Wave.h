#pragma once
#include "GameMode.h"
#include "Trail.h"
#include <vector>

class Wave : public GameMode
{
public:
	Wave();

	void Update(float deltaTime, Input* pInput) override;
	void Draw() const override;

	void ExecuteBehaviour(float deltaTime = 0.f) override;

private:
	Trail m_Trail{ 7.5f, Color4f{ 1.f, 1.f, 0.f, 1.f} };

	int m_VerticalDirection{ -1 };
	const float m_TrailThickness{ 5.f };

	void HandleRotation(float deltaTime) override;
	void HandleGravity(float deltaTime) override;
};