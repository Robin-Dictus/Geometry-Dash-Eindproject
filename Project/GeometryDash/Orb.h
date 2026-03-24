#pragma once
#include "Input.h"
#include "Vector2f.h"

class Level;

class Sprite;
class Texture;

class Orb
{
public:
	Orb(const Vector2f& position, Texture* texture);
	~Orb();

	Vector2f GetPosition() const;

	void SetPosition(const Vector2f& position);
	void SetInput(Input* input);

	void Reset();

	void Draw() const;
	void Update(float deltaTime);

protected:
	void SetTexture(Texture* texture);
	void SetLevel(Level* level);

	Texture* GetTexture() const;
	Level* GetLevel() const;
	
	virtual void ExecuteEffect();

	void DeleteTexture();

private:
	Texture* m_pTexture{};
	Level* m_pLevel{};

	Vector2f m_Position{};

	Input* m_pInput{};
	static const SDL_Scancode m_ActivateKey{ SDL_SCANCODE_SPACE };
	static float m_Radius;

	bool m_IsTriggered{};
	float m_OffsetToCamX{};
	float m_OffsetToCamY{};

	void HandleInput();
};