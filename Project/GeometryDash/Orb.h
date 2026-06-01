#pragma once
#include "Input.h"
#include "Vector2f.h"
#include "RoundParticleSystem.h"

class RoundParticleSystem;
class Level;

class Sprite;
class Texture;

class Orb
{
public:
	explicit Orb(const Vector2f& position, Texture* texture);
	explicit Orb(const Orb&) = default;
	explicit Orb(Orb&&) = default;

	Orb& operator=(const Orb&) = delete;
	Orb& operator=(Orb&&) = delete;

	virtual ~Orb();

	Vector2f GetPosition() const;

	void SetPosition(const Vector2f& position);
	void SetInput(Input* input);

	void Reset();

	virtual void Draw() const;
	virtual void Update(float deltaTime = 0.f);

protected:
	void SetTexture(Texture* texture);
	void SetLevel(Level* level);

	Texture* GetTexture() const;
	Level* GetLevel() const;
	
	virtual void ExecuteEffect();
	virtual void HandleInput();

	RoundParticleSystem& GetParticleSystem();

	void DeleteTexture();

	void DrawParticles() const;
	void UpdateRotation(float deltaTime);

private:
	Texture* m_pTexture{};
	Level* m_pLevel{};

	Vector2f m_Position{};
	RoundParticleSystem m_ParticleSystem{};
	
	float m_CurrentAngle{};
	const float m_RotationSpeed{ 400.f };

	static const SDL_Scancode m_ActivateKey{ SDL_SCANCODE_SPACE };
	static float m_Radius;

	bool m_IsTriggered{};
	float m_OffsetToCamX{};
	float m_OffsetToCamY{};
};