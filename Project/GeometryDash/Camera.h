#pragma once
#include "Vector2f.h"
#include "Tween.h"

class Camera
{
public:
	explicit Camera(float screenWidth, float screenHeight);

	void Aim(float levelW, float levelH, const Vector2f& trackCenter);
	void Reset();

	void Update(float deltaTime);

	static void Move(const Vector2f& velocity);
	static void Move(float x, float y);

	static Vector2f m_POSITION;
	
	static Vector2f m_DrawPosition;

	static float GetScreenWidth();
	static float GetScreenHeight();

	static void ResetTargetYPosition();

	static void SetFollowY(bool shouldYou);

	void Shake(float amplitude, float duration);

private:
	Tween m_FollowPlayerTween{};
	static Tween m_ShakeTween;

	bool m_IsShaking{};

	static float m_ShakeAmplitude;
	static float m_ShakeDuration;

	static bool m_ShouldFollowY;
	static float m_TargetYPosition;

	const float m_LerpDuration{ 0.3f };

	static float m_ScreenWidth;
	static float m_ScreenHeight;
};