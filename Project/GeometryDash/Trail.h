#pragma once
#include "Line.h"
#include <vector>

struct Trail final
{
public:
	explicit Trail(float thickness, const Color4f& color);

	void Update(float velocity);
	void Draw(const Vector2f& position, bool scaleDown = true) const;
	void Reset(const Vector2f& position);

	void Clear();
	void StartNewSegment(const Vector2f& position);

private:
	Color4f m_Color{};
	float m_Thickness{};

	std::vector<Line> m_PastTrailLines{};
	Vector2f m_CurrentLineStart{};

	void DrawPastLines(const Vector2f& position, bool scaleDown) const;
	void DrawOpacityLines(const Vector2f& position, bool scaleDown) const;
};