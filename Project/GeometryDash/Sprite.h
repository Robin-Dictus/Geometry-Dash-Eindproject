#pragma once
#include "Texture.h"
#include "Vector2f.h"

class Sprite final
{
public:
	explicit Sprite(const std::string& path, int cols, int frames, float fps, bool isLooping = true);
	~Sprite();

	void Draw(const Vector2f& position, float scale = 1.f, bool isFlipped = false) const;
	void Draw(const Vector2f& position, float width, float height) const;
	void Draw(const Vector2f& position, float width, float height, const Color4f& drawColor) const;
	void Update(float deltaTime);

	void Reset();

	bool IsCompleted() const;

	Rectf GetSourceRect() const;
	float GetFrameHeight() const;
	float GetFrameWidth() const;

private:
	Texture* m_pTexture;
	int m_Cols{};
	int m_Frames{};
	float m_SecondsPerFrame{};
	float m_AccumulatedSeconds{};
	int m_CurrentFrameIdx{};
	bool m_IsLooping{ true };
};