#pragma once
#include <SDL.h>
#include <vector>
#include <map>

class Input
{
public:
    Input();
    ~Input();
    SDL_GameController* thisController{ nullptr };
    void Update();

    // Keyboard input
    bool GetKey(SDL_Scancode scancode) const;
    bool GetKeyDown(SDL_Scancode scancode) const;
    bool GetKeyUp(SDL_Scancode scancode) const;

    // Controller input
    bool GetButton(SDL_GameController* controller, SDL_GameControllerButton button) const;
    bool GetButtonDown(SDL_GameController* controller, SDL_GameControllerButton button) const;
    bool GetButtonUp(SDL_GameController* controller, SDL_GameControllerButton button) const;
    void SetControllerButtonDown(SDL_GameController* controller, SDL_GameControllerButton button, bool isDown);

    /// <summary>
    /// Vibrates controller with given strength and duration
    /// </summary>
    /// <param name="controller">Which controller to vibrate</param>
    /// <param name="strength">The strength of vibration</param>
    /// <param name="duration">The duration of the vibration in seconds</param>
    void VibrateController(SDL_GameController* controller, int strength, float duration);

    // Mouse input
    bool GetMouseButton(Uint8 button) const;
    bool GetMouseButtonDown(Uint8 button) const;
    bool GetMouseButtonUp(Uint8 button) const;
    void SetMouseButtonDown(Uint8 button, bool isDown);

    // Mouse position
    int GetMouseX() const { return m_mouseX; }
    int GetMouseY() const { return m_mouseY; }
    void SetMousePosition(int x, int y);

    // Mouse movement delta
    int GetMouseDeltaX() const { return m_mouseDeltaX; }
    int GetMouseDeltaY() const { return m_mouseDeltaY; }

    // Mouse wheel
    int GetMouseWheelDelta() const { return m_mouseWheelDelta; }
    void SetMouseWheelDelta(int delta);

private:
    // Keyboard state
    const Uint8* m_pKeyboardState;
    int m_numKeys;
    std::vector<bool> m_previousKeyboardState;

    // Controller state
    std::map<SDL_GameControllerButton, bool> m_currentButtonState;
    std::map<SDL_GameControllerButton, bool> m_previousButtonState;

    // Mouse button state
    std::map<Uint8, bool> m_currentMouseButtonState;
    std::map<Uint8, bool> m_previousMouseButtonState;

    // Mouse position and movement
    int m_mouseX{ 0 };
    int m_mouseY{ 0 };
    int m_previousMouseX{ 0 };
    int m_previousMouseY{ 0 };
    int m_mouseDeltaX{ 0 };
    int m_mouseDeltaY{ 0 };

    // Mouse wheel
    int m_mouseWheelDelta{ 0 };
};