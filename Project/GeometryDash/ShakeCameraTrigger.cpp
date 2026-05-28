#include "pch.h"
#include "ShakeCameraTrigger.h"
#include "Camera.h"

ShakeCameraTrigger::ShakeCameraTrigger(float xPos, Player* pPlayer, Camera* pCamera, float amplitude, float duration)
	: Trigger(xPos, pPlayer)
	, m_Amplitude{ amplitude }
	, m_Duration{ duration }
	, m_pCamera{ pCamera }
{
}

void ShakeCameraTrigger::ExecuteEffect()
{
	m_pCamera->Shake(m_Amplitude, m_Duration);
}