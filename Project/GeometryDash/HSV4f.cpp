#include "pch.h"
#include "HSV4f.h"
#include <cmath>

HSV4f::HSV4f(const Color4f& color)
	: HSV4f{ ColorToHsv(color) }
{
}

HSV4f::HSV4f(float hue, float saturation, float value)
	: hue{ hue }
	, saturation{ saturation }
	, value{ value }
{
}

HSV4f HSV4f::ColorToHsv(const Color4f& color)
{
	HSV4f hsv{};

	hsv.maximum = std::max({ color.r, color.g, color.b });

	hsv.minimum = std::min({ color.r, color.g, color.b });

	hsv.chroma = hsv.maximum - hsv.minimum;

	// value
	hsv.value = hsv.maximum;

	// saturation
	if (hsv.value > 0.f)
	{
		hsv.saturation = hsv.chroma / hsv.maximum;
	}

	// hue
	if (hsv.chroma > 0.f)
	{
		if (hsv.maximum == color.r)
		{
			hsv.hue = (color.g - color.b) / hsv.chroma;
		}

		if (hsv.maximum == color.g)
		{
			hsv.hue = (color.b - color.r) / hsv.chroma + 2;
		}

		if (hsv.maximum == color.b)
		{
			hsv.hue = (color.r - color.g) / hsv.chroma + 4;
		}
	}

	hsv.hue *= 60.f;

	return hsv;
}

Color4f HSV4f::HsvToColor(const HSV4f& hsv)
{
	Color4f color{};

	const float hPrime{ hsv.hue / 60.f };

	int section{ static_cast<int>(floor(hPrime)) % 6 };

	float f{ hPrime - floor(hPrime) };

	float p{ hsv.value * (1 - hsv.saturation) };
	float q{ hsv.value * (1 - hsv.saturation * f) };
	float t{ hsv.value * (1 - hsv.saturation * (1 - f)) };

	switch (section)
	{
	case 0:
		color.r = hsv.value;
		color.g = t;
		color.b = p;
		break;

	case 1:
		color.r = q;
		color.g = hsv.value;
		color.b = p;
		break;

	case 2:
		color.r = p;
		color.g = hsv.value;
		color.b = t;
		break;

	case 3:
		color.r = p;
		color.g = q;
		color.b = hsv.value;
		break;

	case 4:
		color.r = t;
		color.g = p;
		color.b = hsv.value;
		break;
	
	default:
		color.r = hsv.value;
		color.g = p;
		color.b = q;
		break;
	}

	color.a = 1.f;

	return color;
}

Color4f HSV4f::HsvToColor()
{
	return HsvToColor(*this);
}

HSV4f& HSV4f::operator=(const HSV4f& rhs)
{
	this->hue = rhs.hue;
	this->saturation = rhs.saturation;
	this->value = rhs.value;
	this->maximum = rhs.maximum;
	this->minimum = rhs.minimum;
	this->chroma = rhs.chroma;

	return *this;
}

bool HSV4f::operator==(const HSV4f& rhs)
{
	return
		this->hue			== rhs.hue &&
		this->saturation	== rhs.saturation &&
		this->value			== rhs.value;
}

bool HSV4f::operator!=(const HSV4f& rhs)
{
	return
		this->hue			!= rhs.hue ||
		this->saturation	!= rhs.saturation ||
		this->value			!= rhs.value;
}

HSV4f HSV4f::ZeroHSV()
{
	return HSV4f
	{
		0.f,
		0.f,
		0.f
	};
}