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

    float easedProgress{};

    switch (ease)
    {
	case Ease::InSine:
		easedProgress = EaseInSine(tweenProgress);
		break;

	case Ease::OutSine:
		easedProgress = EaseOutSine(tweenProgress);
		break;

	case Ease::InOutSine:
		easedProgress = EaseInOutSine(tweenProgress);
		break;

	case Ease::InQuad:
		easedProgress = EaseInQuad(tweenProgress);
		break;

	case Ease::OutQuad:
		easedProgress = EaseOutQuad(tweenProgress);
		break;

	case Ease::InOutQuad:
		easedProgress = EaseInOutQuad(tweenProgress);
		break;

	case Ease::InCubic:
		easedProgress = EaseInCubic(tweenProgress);
		break;

	case Ease::OutCubic:
		easedProgress = EaseOutCubic(tweenProgress);
		break;

	case Ease::InOutCubic:
		easedProgress = EaseInOutCubic(tweenProgress);
		break;

	case Ease::InQuart:
		easedProgress = EaseInQuart(tweenProgress);
		break;

	case Ease::OutQuart:
		easedProgress = EaseOutQuart(tweenProgress);
		break;

	case Ease::InOutQuart:
		easedProgress = EaseInOutQuart(tweenProgress);
		break;

	case Ease::InQuint:
		easedProgress = EaseInQuint(tweenProgress);
		break;

	case Ease::OutQuint:
		easedProgress = EaseOutQuint(tweenProgress);
		break;

	case Ease::InOutQuint:
		easedProgress = EaseInOutQuint(tweenProgress);
		break;

	case Ease::InElastic:
		easedProgress = EaseInElastic(tweenProgress);
		break;

	case Ease::OutElastic:
		easedProgress = EaseOutElastic(tweenProgress);
		break;

	case Ease::InOutElastic:
		easedProgress = EaseInOutElastic(tweenProgress);
		break;

	case Ease::InBounce:
		easedProgress = EaseInBounce(tweenProgress);
		break;

	case Ease::OutBounce:
		easedProgress = EaseOutBounce(tweenProgress);
		break;
    }

    currentPosition.x = startPosition.x + (endPosition.x - startPosition.x) * easedProgress;
    currentPosition.y = startPosition.y + (endPosition.y - startPosition.y) * easedProgress;

    return currentPosition;
}

float Tween::Lerp(float currentPosition, float endPosition, float duration, Ease ease, float deltaTime)
{
	tweenProgress += deltaTime / duration;

	if (tweenProgress > 1.0f)
	{
		tweenProgress = 1.0f;
		completedTween = true;
	}

	float easedProgress{};

	switch (ease)
	{
	case Ease::InSine:
		easedProgress = EaseInSine(tweenProgress);
		break;

	case Ease::OutSine:
		easedProgress = EaseOutSine(tweenProgress);
		break;

	case Ease::InOutSine:
		easedProgress = EaseInOutSine(tweenProgress);
		break;

	case Ease::InQuad:
		easedProgress = EaseInQuad(tweenProgress);
		break;

	case Ease::OutQuad:
		easedProgress = EaseOutQuad(tweenProgress);
		break;

	case Ease::InOutQuad:
		easedProgress = EaseInOutQuad(tweenProgress);
		break;

	case Ease::InCubic:
		easedProgress = EaseInCubic(tweenProgress);
		break;

	case Ease::OutCubic:
		easedProgress = EaseOutCubic(tweenProgress);
		break;

	case Ease::InOutCubic:
		easedProgress = EaseInOutCubic(tweenProgress);
		break;

	case Ease::InQuart:
		easedProgress = EaseInQuart(tweenProgress);
		break;

	case Ease::OutQuart:
		easedProgress = EaseOutQuart(tweenProgress);
		break;

	case Ease::InOutQuart:
		easedProgress = EaseInOutQuart(tweenProgress);
		break;

	case Ease::InQuint:
		easedProgress = EaseInQuint(tweenProgress);
		break;

	case Ease::OutQuint:
		easedProgress = EaseOutQuint(tweenProgress);
		break;

	case Ease::InOutQuint:
		easedProgress = EaseInOutQuint(tweenProgress);
		break;

	case Ease::InElastic:
		easedProgress = EaseInElastic(tweenProgress);
		break;

	case Ease::OutElastic:
		easedProgress = EaseOutElastic(tweenProgress);
		break;

	case Ease::InOutElastic:
		easedProgress = EaseInOutElastic(tweenProgress);
		break;

	case Ease::InBounce:
		easedProgress = EaseInBounce(tweenProgress);
		break;

	case Ease::OutBounce:
		easedProgress = EaseOutBounce(tweenProgress);
		break;
	}

	return startValue + (endPosition - startValue) * easedProgress;
}


Vector2f Tween::Shake(Vector2f& original, float amplitude, float duration)
{
	tweenProgress += duration;

	if (tweenProgress >= 1.0f)
	{
		tweenProgress = 1.f;
		completedTween = true;
	}

	float shakeAmount = EaseShake(tweenProgress);

	// willekeurige richting
	float offsetX = ((rand() % 200) / 100.f - 1.f) * amplitude * shakeAmount;
	float offsetY = ((rand() % 200) / 100.f - 1.f) * amplitude * shakeAmount;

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