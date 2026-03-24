#pragma once
#include "Vector2f.h"
#include <utils.h>
#include <cmath>

enum class Ease
{
	InSine,

	OutSine,

	InOutSine,

	InQuad,

	OutQuad,

	InOutQuad,

	InCubic,

	OutCubic,

	InOutCubic,

	InQuart,

	OutQuart,

	InOutQuart,

	InQuint,

	OutQuint,

	InOutQuint,

	InElastic,

	OutElastic,

	InOutElastic,

	InBounce,

	OutBounce,
	
	Shake
};

struct Tween
{
	float startValue{};
	float endValue{};

	Vector2f startPosition{};
	Vector2f endPosition{};
	float tweenProgress{};
	bool completedTween{ true };

	bool IsCompleted();

	Vector2f Lerp(Vector2f& currentPosition, Vector2f& endPosition, float duration, Ease ease, float deltaTime);
	float Lerp(float currentPosition, float endPosition, float duration, Ease ease, float deltaTime);

	void StartLerp(const Vector2f startPos, bool resetCompletedTween = false);
	void StartLerp(float startFloat, float endFloat, bool resetCompletedTween = false );

	float EaseShake(float t)
	{
		// t = [0..1]
		float amplitude = 1.0f - t;              // fade out
		float frequency = 10.0f;                 // higher = faster shake
		return sinf(t * frequency) * amplitude;  // shaking curve
	}

	Vector2f Shake(Vector2f& original, float amplitude, float duration);
	float ShakeRotation(float original, float amplitude, float duration);
};