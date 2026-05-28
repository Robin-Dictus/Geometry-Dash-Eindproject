#pragma once
#include "Vector2f.h"
#include "Player.h"

class Texture;

class PlayerSpeedModifier
{
public:
	PlayerSpeedModifier(const Vector2f& position, Player* pPlayer, Player::SpeedState speed, Texture* pTexture);
	PlayerSpeedModifier(const Vector2f& position, Player* pPlayer, Player::SpeedState speed, Texture* pTexture, float rotation);
	virtual ~PlayerSpeedModifier() = default;

	void Draw() const;
	void Update();

	Rectf GetRect() const;

private:
	Vector2f m_Position{};
	Player* m_pPlayer{};

	Player::SpeedState m_Speed{};
	Texture* m_pTexture{};

	Rectf m_Rect{};
	float m_Rotation{};

	bool IsCollidingWithPlayer() const;
	void ChangeSpeed();
};