#pragma once
#include "Vector2f.h"
#include "Tween.h"
#include <vector>

class Texture;
class Player;

class Background final
{
public:
	Background(Player* pPlayer, Texture* pTexture);
	~Background();

	void Draw() const;
	void Update(float deltaTime);

	static void Reset();

	void SetThemeColor(const Color4f& targetColor, float duration);

private:
	Color4f m_CurrentColor{ 1.f, 1.f, 1.f, 1.f };
	static Vector2f m_Position;
	Tween m_ColorTweenR{};
	Tween m_ColorTweenB{};
	Tween m_ColorTweenG{};

	const float m_MaxPositionX{ -1000.f };
	const float m_TeleportPositionX{ 0 };
	const float m_SpeedScale{ 0.05f };

	float m_Speed{};
	float m_Duration{};

	Texture* m_pTexture{};
	Player* m_pPlayer{};
};