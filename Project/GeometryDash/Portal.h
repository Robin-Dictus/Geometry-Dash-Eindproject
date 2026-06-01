#pragma once
#include "Vector2f.h"
#include "SpreadParticleSystem.h"
#include <vector>

class Player;
class Texture;

class Portal
{
public:
	explicit Portal() = default;
	explicit Portal(const Vector2f& position, Player* pPlayer, Texture* pTexture, float rotation);
	explicit Portal(const Portal&) = default;
	explicit Portal(Portal&&) = default;

	Portal& operator=(const Portal&) = default;
	Portal& operator=(Portal&&) = default;

	virtual ~Portal() = default;

	virtual void Update(float deltaTime);
	virtual void Draw() const;

	virtual void ExecuteEffect() = 0;

protected:
	Texture* m_pTexture{};
	Player* m_pPlayer{};

	void SetRect(const Rectf& rect);
	void SetBounds(const std::vector<Vector2f>& bounds);

	Rectf GetRect() const;
	std::vector<Vector2f> GetBounds() const;
	
	float GetRotation() const;
	SpreadParticleSystem& GetParticleSystem();

private:
	Vector2f m_Position{};
	SpreadParticleSystem m_ParticleSystem;
	
	Rectf m_Rect{};
	std::vector<Vector2f> m_Bounds{};

	float m_Rotation{};
};