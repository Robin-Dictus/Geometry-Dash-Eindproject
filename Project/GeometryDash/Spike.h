#pragma once
#include "Obstacle.h"

class Spike : public Obstacle
{
public:
	Spike(const Vector2f& position);

	void Update(float deltaTime) override;

private:
	const float m_Width{ 50.f };
	const float m_Height{ 50.f };

	void UpdateVertices();
};