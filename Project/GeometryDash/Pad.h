#pragma once
#include "Vector2f.h"
#include "Texture.h"
#include "Level.h"
#include "StraightParticleSystem.h"

class Pad
{
public:
	explicit Pad(const Vector2f& position, Level* level, Texture* texture, bool flipped = false);
	explicit Pad(float x, float y, Level* level, Texture* texture);
	explicit Pad(const Pad&) = default;
	explicit Pad(Pad&&) = default;

	Pad& operator=(const Pad&) = delete;
	Pad& operator=(Pad&&) = delete;

	virtual ~Pad() = default;

	void Draw() const;
	void Update(float deltaTime);
	
	void CreateParticleSystem();
	void ChangeColor(const Color4f& color);
	void SetFlipped(bool flipped);
	Rectf GetBounds() const;

protected:
	Level* GetLevel() const;
	virtual void ExecuteEffect();
	void SetTargetHeight(float power, float spiderPower, float robotPower);

	float GetJumpPower() const;
	
private:
	Vector2f m_Position;
	Level* m_pLevel;
	Texture* m_pTexture;

	StraightParticleSystem m_ParticleSystem;
	Color4f m_Color;

	bool m_Overlapped{};
	float m_OffsetToCamX{};
	float m_OffsetToCamY{};

	bool m_Flipped{};

	float m_TargetHeight{};
	float m_JumpPower{};
	float m_JumpPowerCube{};
	float m_JumpPowerSpider{};
	float m_JumpPowerRobot{};
	
	float m_PixelSize{ Level::GetCellSize() };
};