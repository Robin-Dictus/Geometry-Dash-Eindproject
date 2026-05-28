#pragma once

class Player;

class Trigger
{
public:
	explicit Trigger(float xPosition, Player* pPlayer);
	virtual ~Trigger() = default;

	virtual void Update(float deltaTime = 0.f);
	void Draw() const; // debugging only yk

	virtual void Reset();


protected:
	virtual void ExecuteEffect() = 0;

private:
	float m_PositionX{};
	Player* m_pPlayer{};
	
	bool m_Activated{};
};