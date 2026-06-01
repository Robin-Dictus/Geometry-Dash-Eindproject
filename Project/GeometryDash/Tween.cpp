#include "pch.h"
#include "Game.h"
#include "Tween.h"

using namespace utils;

Vector2f Tween::Lerp(Vector2f& currentPosition, Vector2f& endPosition, float duration, Ease ease, float deltaTime)
{
    tweenProgress += deltaTime / duration;

    if (tweenProgress >= 1.0f)
    {
        tweenProgress = 1.0f;
        completedTween = true;
    }

	float easedProgress{ GetXValue(ease) };

    currentPosition.x = startPosition.x + (endPosition.x - startPosition.x) * easedProgress;
    currentPosition.y = startPosition.y + (endPosition.y - startPosition.y) * easedProgress;

    return currentPosition;
}

float Tween::Lerp(float& currentPosition, float endPosition, float duration, Ease ease, float deltaTime)
{
	tweenProgress += deltaTime / duration;

	if (tweenProgress >= 1.0f)
	{
		tweenProgress = 1.0f;
		completedTween = true;
	}

	float easedProgress{ GetXValue(ease) };

	currentPosition = startValue + (endPosition - startValue) * easedProgress;

	return currentPosition;
}

Color4f Tween::Lerp(Color4f& currentColor, Color4f& endColor, float duration, Ease ease, float deltaTime)
{
	tweenProgress += deltaTime / duration;

	if (tweenProgress >= 1.0f)
	{
		tweenProgress = 1.0f;
		completedTween = true;
	}

	float easedProgress{ GetXValue(ease) };

	currentColor.r = startColor.r + (endColor.r - startColor.r) * easedProgress;
	currentColor.g = startColor.g + (endColor.g - startColor.g) * easedProgress;
	currentColor.b = startColor.b + (endColor.b - startColor.b) * easedProgress;

	return currentColor;
}

Vector2f Tween::LerpCubicBezier(const Vector2f& point1, const Vector2f& point2, const Vector2f& point3, Ease ease, float duration, float deltaTime)
{
	tweenProgress += deltaTime / duration;

	if (tweenProgress >= 1.0f)
	{
		tweenProgress = 1.0f;
		completedTween = true;
	}

	float easedProgress{ GetXValue(ease) };

	const Vector2f newPos
	{
		powf(1 - tweenProgress, 3) * startPosition + (3 * powf(1 - tweenProgress, 2) * tweenProgress * point1)
		+ (3 * (1 - tweenProgress) * powf(tweenProgress, 2) * point2) + (powf(tweenProgress, 3) * point3)
	};

	return newPos;
}

float Tween::GetXValue(Ease ease)
{
	const float eases[20]
	{
		tweenProgress,
		EaseInSine(tweenProgress),
		EaseOutSine(tweenProgress),
		EaseInOutSine(tweenProgress),
		EaseInQuad(tweenProgress),
		EaseOutQuad(tweenProgress),
		EaseInOutQuad(tweenProgress),
		EaseInCubic(tweenProgress),
		EaseOutCubic(tweenProgress),
		EaseInOutCubic(tweenProgress),
		EaseInQuart(tweenProgress),
		EaseOutQuart(tweenProgress),
		EaseInOutQuart(tweenProgress),
		EaseInQuint(tweenProgress),
		EaseInOutQuint(tweenProgress),
		EaseInElastic(tweenProgress),
		EaseOutElastic(tweenProgress),
		EaseInOutElastic(tweenProgress),
		EaseInBounce(tweenProgress),
		EaseOutBounce(tweenProgress),
	};

	const int index{ static_cast<int>(ease) };

	return eases[index];
}


Vector2f Tween::Shake(Vector2f& original, float amplitude, float duration, float deltaTime)
{
	tweenProgress += deltaTime / duration;

	if (tweenProgress >= 1.0f)
	{
		tweenProgress = 1.f;
		completedTween = true;
	}

	float shakeAmount = EaseShake(tweenProgress);

	const int variance{ 75 };

	float offsetX = ((rand() % variance) / 100.f - 1.f) * amplitude * shakeAmount;
	float offsetY = ((rand() % variance) / 100.f - 1.f) * amplitude * shakeAmount;

	return Vector2f{ original.x + offsetX, original.y + offsetY };
}

float Tween::ShakeRotation(float original, float amplitude, float duration)
{
	tweenProgress += duration;

	if (tweenProgress >= 1.0f)
	{
		tweenProgress = 1.f;
		completedTween = true;
	}

	float shakeAmount = EaseShake(tweenProgress);

	// willekeurige richting
	float offset = ((rand() % 200) / 100.f - 1.f) * amplitude * shakeAmount;

	return original + offset;
}

bool Tween::IsCompleted()
{
	return completedTween;
}

void Tween::StartLerp(Vector2f startPos, bool resetCompletedTween)
{
	if (resetCompletedTween)
	{
		tweenProgress = 0.f;
		completedTween = false;
	}

    startPosition = startPos;
}

void Tween::StartLerp(const Color4f& startColor, bool resetCompletedTween)
{
	if (resetCompletedTween)
	{
		tweenProgress = 0.f;
		completedTween = false;
	}

    this->startColor = startColor;
}

void Tween::StartLerp(const Color4f& startColor, const Color4f& endColor, bool resetCompletedTween)
{
	if (resetCompletedTween)
	{
		tweenProgress = 0.f;
		completedTween = false;
	}

    this->startColor = startColor;
    this->endColor = endColor;
}

float Tween::EaseShake(float t)
{
	float amplitude = 1.0f - t;              // fade out
	float frequency = 10.0f;                 // higher = faster shake
	return sinf(t * frequency) * amplitude;  // shaking curve
}

void Tween::StartLerp(float startFloat, float endFloat, bool resetCompletedTween)
{
	if (resetCompletedTween)
	{
		tweenProgress = 0.f;
		completedTween = false;
	}

	startValue = startFloat;
	endValue = endFloat;

}