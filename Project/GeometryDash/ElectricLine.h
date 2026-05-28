#pragma once
#include "Obstacle.h"

class Player;

class ElectricLine final : public Obstacle
{
public:
	explicit ElectricLine() = default;
	explicit ElectricLine(const Vector2f& firstPosition, const Vector2f& secondPosition);

	ElectricLine& operator=(const ElectricLine& rhs) = delete;

	virtual bool IsColliding(Player* player) const override;
	virtual Rectf GetRect() const override;

	virtual void Update(float deltaTime) override;
	virtual void Draw() const override;

private:
	Vector2f m_FirstPointPos{};
	Vector2f m_SecondPointPos{};

	std::vector<Vector2f> m_Vertices{};

	bool m_FirstPointIsUpward{ true };

	float m_NewGenTimer{};
	float m_NewGenDelay{ 0.075f };

	const float m_ElectricityThickness{ 4.f };

	void GenerateNewVertices();

	void DrawElectricity(const Color4f& color, float thickness) const;
	void DrawElectricityGlow(const Color4f& color) const;
};