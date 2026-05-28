#pragma once
#include "Trigger.h"

class Camera;

class ShakeCameraTrigger : public Trigger
{
public:
	explicit ShakeCameraTrigger(float xPos, Player* pPlayer, Camera* pCamera, float amplitude, float duration);

private:
	float m_Amplitude;
	float m_Duration;

	Camera* m_pCamera;

	void ExecuteEffect() override;
};