#pragma once
struct HSV4f
{
	explicit HSV4f() = default;

	explicit HSV4f(const Color4f& colorRef);
	explicit HSV4f(float hue, float saturation, float value);

	HSV4f& operator=(const HSV4f& rhs);
	bool operator==(const HSV4f& rhs);
	bool operator!=(const HSV4f& rhs);

	static HSV4f ZeroHSV();

	float hue{ 0.f };
	float saturation{ 0.f };
	float value{ 0.f };

	float minimum{};
	float maximum{};

	float chroma{};

	static HSV4f ColorToHsv(const Color4f& color);
	
	Color4f HsvToColor();
	static Color4f HsvToColor(const HSV4f& hsv);
};