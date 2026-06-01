#pragma once
#include "Obstacle.h"

class Spike final : public Obstacle
{
public:
	explicit Spike(const Vector2f& position, float width = 50.f, float height = 50.f, bool flipped = false);

	void Update(float deltaTime) override;
	void Draw() const override;

private:
	float m_Width{ 50.f };
	float m_Height{ 50.f };

	bool m_Flipped{};

	void UpdateVertices();
};