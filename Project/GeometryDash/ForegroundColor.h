#pragma once
#include "Vector2f.h"
#include "Tween.h"
#include <vector>

class Texture;

class ForegroundColor final
{
public:
	explicit ForegroundColor() = default;
	explicit ForegroundColor(const Color4f& color, int id);
	
	Color4f GetBaseColor();
	Color4f GetColor();
	Color4f GetDrawColor();

	void Reset();

	void Update(float deltaTime);

	int GetId() const;
	bool IsPulsing() const;
	void SetPulsing(bool isPulsing);

	void SetColor(const Color4f& color);

	void SetThemeColor(const Color4f& targetColor, float duration);

private:
	Color4f m_DefaultColor{};
	int m_Id;

	bool m_IsPulsing;

	Color4f m_DrawColor{};
	Color4f m_CurrentColor{};
	Tween m_ColorTween{};
	
	float m_Duration;
};