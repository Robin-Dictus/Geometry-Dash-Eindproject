#pragma once
#include "Orb.h"
#include "Vector2f.h"

class Texture;
class Level;
class Sprite;
class Player;

class DashOrb : public Orb
{
public:
	explicit DashOrb(const Vector2f& position, Texture* texture, Level* pLevel, Sprite* animation);
	explicit DashOrb(const DashOrb&) = default;
	explicit DashOrb(DashOrb&&) = default;
	
	DashOrb& operator=(DashOrb& other);
	DashOrb& operator=(DashOrb&& other) = default;

	~DashOrb() = default;

	void Update(float deltaTime = 0.f) override;
	void Draw() const override;

protected:
	Player* GetPlayer() const;
	void ResetDashing();

	bool IsDashing() const;

	void HandleInput() override;
	void ExecuteEffect() override;

private:
	Player* m_pPlayer{};
	Sprite* m_pDashingAnimation{};

	float m_DashYposition{};
	bool m_IsDashing{};

	void DrawOrb() const;
	void DrawDashAnimation() const;
};