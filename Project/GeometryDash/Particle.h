#pragma once
#include "Vector2f.h"
#include "Tween.h"

class Particle final
{
public:
	explicit Particle(const Vector2f& direction, const Vector2f& startPos, float duration, const Color4f& color, float length, bool reversing = false);
	explicit Particle(const Particle&) = default;
	explicit Particle(Particle&&) = default;

	Particle& operator=(const Particle& rhs);
	Particle& operator=(Particle&&) = default;

	~Particle() = default;

	void Draw() const;
	void Update(float deltaTime);

	Vector2f GetPosition() const;

	bool IsVisible() const;

private:
	float m_Size{ 5.f };
	float m_StartSize{};

	Vector2f m_Direction{};
	Vector2f m_StartPosition{};
	Vector2f m_Position{};

	float m_Duration{};
	float m_Length{};

	bool m_Reversing{};

	Color4f m_Color{};

	Tween m_PositionTween{};
	Tween m_ScaleTween{};
};