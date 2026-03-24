#pragma once
#include "Vector2f.h"
#include "Texture.h"
#include "Level.h"

class Pad
{
public:
	Pad(const Vector2f& position, Level* level, Texture* texture);
	Pad(float x, float y, Level* level, Texture* texture);
	~Pad();

	void Draw() const;
	void Update();

protected:
	Level* GetLevel() const;
	virtual void ExecuteEffect();

private:
	Vector2f m_Position;
	Level* m_pLevel;
	Texture* m_pTexture;

	bool m_Overlapped{};
	float m_OffsetToCamX{};
	float m_OffsetToCamY{};
	
	float m_PixelSize{ 30.f };

	Rectf GetBounds() const;
};