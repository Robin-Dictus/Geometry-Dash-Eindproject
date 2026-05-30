#pragma once
#include "Obstacle.h"
#include "Vector2f.h"

class SpinningFire final : public Obstacle
{
public:
	explicit SpinningFire(const Vector2f& position, int id, const std::string& svgPath);
	~SpinningFire() override;

	virtual void Draw() const override;
	virtual void Update(float deltaTime) override;

	void UpdateRotatedVertices();

	Vector2f* GetRotation();

private:
	std::vector<Vector2f> m_OriginalVertices{};

	Vector2f* m_pRotationVector{};
};