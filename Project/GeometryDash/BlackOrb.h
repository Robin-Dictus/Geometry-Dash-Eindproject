#pragma once
#include "Orb.h"

class Texture;

class BlackOrb final : public Orb
{
public:
	explicit BlackOrb(const Vector2f& position, Texture* sprite, Level* level);
	explicit BlackOrb(const BlackOrb&) = default;
	explicit BlackOrb(BlackOrb&&) = default;

	BlackOrb& operator=(const BlackOrb&) = delete;
	BlackOrb& operator=(BlackOrb&&) = delete;

	~BlackOrb();

	void ExecuteEffect() override;

private:
	static int m_NumInstances;
};