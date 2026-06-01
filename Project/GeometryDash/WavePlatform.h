#pragma once
#include "Vector2f.h"
#include <vector>

class ForegroundColor;
class Texture;

class WavePlatform final
{
public:
	explicit WavePlatform(const Vector2f& position, const std::vector<std::vector<Vector2f>>& vertices, Texture* pTexture, ForegroundColor* color);
	explicit WavePlatform(const WavePlatform&) = default;
	explicit WavePlatform(WavePlatform&&) = default;

	WavePlatform& operator=(const WavePlatform&) = delete;
	WavePlatform& operator=(WavePlatform&&) = delete;

	~WavePlatform();

	void Draw() const;

	std::vector<std::vector<Vector2f>> GetVertices() const;

private:
	Vector2f m_Position{};
	std::vector<std::vector<Vector2f>> m_Vertices{};
	Texture* m_pTexture{};

	ForegroundColor* m_pForegroundColor{};

	float m_HighestY{ -9999.f };
	float m_LowestY{ 9999.f };
};