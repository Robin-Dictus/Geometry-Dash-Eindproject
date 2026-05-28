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

	static Color4f GetCurrentColor();
	static Color4f GetBaseColor();

	bool IsPulsing() const;
	void SetPulsing(bool isPulsing);

	void SetThemeColor(const Color4f& targetColor, float duration);

private:
	static Color4f m_CurrentColor;
	static Color4f m_BaseColor;
	static Vector2f m_Position;
	
	static Tween m_ColorTween;
	
	const float m_MaxPositionX{ -1000.f };
	const float m_TeleportPositionX{ 0 };
	const float m_SpeedScale{ 15.f };

	const float m_Scale{ 1.f };

	float m_Speed{};
	float m_Duration{};

	bool m_IsPulsing{};

	Texture* m_pTexture{};
	Player* m_pPlayer{};
};