#pragma once
#include "Vector2f.h"

class Camera
{
public:
	static void Move(const Vector2f& velocity);
	static void Move(float x, float y);

	static Vector2f m_POSITION;
};