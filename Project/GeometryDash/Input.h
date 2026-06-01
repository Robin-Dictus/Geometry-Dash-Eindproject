#pragma once
#include <SDL.h>
#include <vector>
#include <map>

class Input final
{
public:
    explicit Input();
    explicit Input(const Input&) = default;
    explicit Input(Input&&) = default;

    Input& operator=(const Input&) = default;
    Input& operator=(Input&&) = default;

    ~Input();

    void Update();

    bool GetKey(SDL_Scancode scancode) const;
    bool GetKeyDown(SDL_Scancode scancode) const;
    bool GetKeyUp(SDL_Scancode scancode) const;

    bool GetMouseButton(Uint8 button) const;
    bool GetMouseButtonDown(Uint8 button) const;
    bool GetMouseButtonUp(Uint8 button) const;
    void SetMouseButtonDown(Uint8 button, bool isDown);

private:
    const Uint8* m_pKeyboardState;
    int m_numKeys;
    std::vector<bool> m_previousKeyboardState;

    std::map<Uint8, bool> m_currentMouseButtonState;
    std::map<Uint8, bool> m_previousMouseButtonState;
};