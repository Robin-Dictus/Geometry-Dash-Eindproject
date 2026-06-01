#pragma once
#include "Portal.h"
#include "SpreadParticleSystem.h"

class Player;
class Texture;

class Teleportal final : public Portal
{
public:
    enum class Type
    {
        Blue = 0,
        Orange = 1
    };

    explicit Teleportal(const Vector2f& bluePosition, const Vector2f& orangePosition, Player* pPlayer, Texture* pTexture, float rotation = 0.f, float rotationOrange = 0.f);

    void Draw() const override;
    void Update(float deltaTime) override;
    void ExecuteEffect() override;

private:
    void DrawPortal(Type type) const;

    Vector2f m_PositionBlue;
    Vector2f m_PositionOrange;
    float m_RotationBlue;
    float m_RotationOrange;

    SpreadParticleSystem m_ParticleSystemBlue;
    SpreadParticleSystem m_ParticleSystemOrange;
    
    void SetupParticleSystems();
};