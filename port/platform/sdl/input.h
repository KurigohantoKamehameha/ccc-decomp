// Which key and which button of the gamepad does what, as the player chose it in the PC Settings.
#ifndef PORT_INPUT_H
#define PORT_INPUT_H

#include "../../settings.h"

#include <SDL3/SDL.h>

// The bits of a PSP button.
enum {
    PAD_SELECT = 0x0001,
    PAD_START = 0x0008,
    PAD_UP = 0x0010,
    PAD_RIGHT = 0x0020,
    PAD_DOWN = 0x0040,
    PAD_LEFT = 0x0080,
    PAD_L = 0x0100,
    PAD_R = 0x0200,
    PAD_TRIANGLE = 0x1000,
    PAD_CIRCLE = 0x2000,
    PAD_CROSS = 0x4000,
    PAD_SQUARE = 0x8000
};

// The buttons of the PSP that a key stands for.
uint32_t Input_GetKeyButtons(SDL_Scancode key);
uint32_t Input_GetGamepadButtons(SDL_Gamepad *gamepad);
int Input_IsKeyHeld(InputAction action);
int Input_IsGamepadHeld(SDL_Gamepad *gamepad, InputAction action);
// Remembers the actions of the port itself.
void Input_NoteKey(SDL_Scancode key);
void Input_NoteGamepad(SDL_Gamepad *gamepad);
// Whether the mouse or the keyboard was used last
void Input_NoteDevice(int isMouse);
// Takes the event if the player is choosing a new key or button.
int Input_Capture(const SDL_Event *event);
// What was pressed for choosing does nothing else until it is released.
int Input_IsSilent(SDL_Gamepad *gamepad);

#endif
