#pragma once
#include "Obstacle.h"

class Sprite;

class FireBall : public Obstacle
{
public:
	FireBall(const Vector2f& position, int id, float rotation);
	FireBall(float x, float y, int id, float rotation);
	~FireBall() override;

	virtual void Draw() const override;
	virtual void Update(float deltaTime) override;

	bool IsColliding(Player* player) const override;

	void Reset() override;

	virtual Rectf GetRect() const override;

private:

	static const int m_AmountColumns;
	static const int m_AmountFrames;
	static const float m_Fps;

	static const float m_TargetHeight;

	static float m_SpriteWidth;

	float m_Rotation{};

	static int m_NumInstances;
	static Sprite* m_pSprite;

	Vector2f m_StartPos{};
};