#pragma once
struct HSV3f final
{
	explicit HSV3f() = default;

	explicit HSV3f(float hue, float saturation, float value);
	explicit HSV3f(const Color4f& colorRef);
	explicit HSV3f(const HSV3f& rhs);
	explicit HSV3f(HSV3f&& rhs) = default;

	HSV3f& operator=(const HSV3f& rhs);
	HSV3f& operator=(HSV3f&&) = default;

	bool operator==(const HSV3f& rhs);
	bool operator!=(const HSV3f& rhs);

	~HSV3f() = default;

	static HSV3f& ZeroHSV();

	float hue{ 0.f };
	float saturation{ 0.f };
	float value{ 0.f };

	float minimum{};
	float maximum{};

	float chroma{};

	static HSV3f& ColorToHsv(const Color4f& color);
	
	Color4f HsvToColor();
	static Color4f HsvToColor(const HSV3f& hsv);
};