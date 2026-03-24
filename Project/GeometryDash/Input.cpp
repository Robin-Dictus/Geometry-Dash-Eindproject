#include "pch.h"
#include "Input.h"
#include <algorithm>
#include <iostream>
Input::Input()
    : m_pKeyboardState{ nullptr }
    , m_numKeys{ 0 }
{
    m_pKeyboardState = SDL_GetKeyboardState(&m_numKeys);
    m_previousKeyboardState.resize(m_numKeys, false);
}
Input::~Input()
{
}
void Input::Update()
{
    if (m_pKeyboardState != nullptr)
    {
        for (int i{ 0 }; i < m_numKeys; ++i)
        {
            m_previousKeyboardState[i] = (m_pKeyboardState[i] == 1);
        }
    }
    m_previousButtonState = m_currentButtonState;
    m_previousMouseButtonState = m_currentMouseButtonState;

}
#pragma region keyboard input
bool Input::GetKey(SDL_Scancode scancode) const
{
    if (m_pKeyboardState != nullptr && scancode < m_numKeys)
    {
        return m_pKeyboardState[scancode] == 1;
    }
    return false;
}
bool Input::GetKeyDown(SDL_Scancode scancode) const
{
    if (scancode >= m_numKeys)
    {
        return false;
    }
    bool isCurrentlyDown = GetKey(scancode);
    bool wasPreviouslyUp = !m_previousKeyboardState[scancode];
    return isCurrentlyDown && wasPreviouslyUp;
}
bool Input::GetKeyUp(SDL_Scancode scancode) const
{
    if (scancode >= m_numKeys)
    {
        return false;
    }
    bool isCurrentlyUp = !GetKey(scancode);
    bool wasPreviouslyDown = m_previousKeyboardState[scancode];
    return isCurrentlyUp && wasPreviouslyDown;
}
#pragma endregion keyboard input


#pragma region Controller Input
void Input::SetControllerButtonDown(SDL_GameController* controller, SDL_GameControllerButton button, bool isDown)
{
    if (controller == thisController)
    {
        // Dit wordt aangeroepen vanuit de SDL event handlers in Core/Game.cpp
        m_currentButtonState[button] = isDown;
    }
}
bool Input::GetButton(SDL_GameController* controller, SDL_GameControllerButton button) const
{
    // Check de continue status
    auto it = m_currentButtonState.find(button);
    if (it != m_currentButtonState.end())
    {
        return it->second;
    }
    return false;
}
bool Input::GetButtonDown(SDL_GameController* controller, SDL_GameControllerButton button) const
{
    bool isCurrentlyDown = GetButton(controller, button);
    auto it = m_previousButtonState.find(button);
    bool wasPreviouslyDown = (it != m_previousButtonState.end()) ? it->second : false;
    return isCurrentlyDown && !wasPreviouslyDown;
}
bool Input::GetButtonUp(SDL_GameController* controller, SDL_GameControllerButton button) const
{
    bool isCurrentlyUp = !GetButton(controller, button);
    auto it = m_previousButtonState.find(button);
    bool wasPreviouslyDown = (it != m_previousButtonState.end()) ? it->second : false;
    return isCurrentlyUp && wasPreviouslyDown;
}
void Input::VibrateController(SDL_GameController* controller, int strength, float duration)
{
    SDL_GameControllerRumble(controller, strength / 2, strength, duration * 1000);
}
#pragma endregion Controller Input


#pragma region Mouse Input
void Input::SetMouseButtonDown(Uint8 button, bool isDown)
{
    m_currentMouseButtonState[button] = isDown;
}

bool Input::GetMouseButton(Uint8 button) const
{
    auto it = m_currentMouseButtonState.find(button);
    if (it != m_currentMouseButtonState.end())
    {
        return it->second;
    }
    return false;
}

bool Input::GetMouseButtonDown(Uint8 button) const
{
    bool isCurrentlyDown = GetMouseButton(button);
    auto it = m_previousMouseButtonState.find(button);
    bool wasPreviouslyDown = (it != m_previousMouseButtonState.end()) ? it->second : false;
    return isCurrentlyDown && !wasPreviouslyDown;
}

bool Input::GetMouseButtonUp(Uint8 button) const
{
    bool isCurrentlyUp = !GetMouseButton(button);
    auto it = m_previousMouseButtonState.find(button);
    bool wasPreviouslyDown = (it != m_previousMouseButtonState.end()) ? it->second : false;
    return isCurrentlyUp && wasPreviouslyDown;
}

void Input::SetMousePosition(int x, int y)
{
    m_mouseX = x;
    m_mouseY = y;
}

void Input::SetMouseWheelDelta(int delta)
{
    m_mouseWheelDelta = delta;
}
#pragma endregion Mouse Input