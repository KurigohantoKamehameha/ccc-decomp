// Which key and which button of the gamepad does what, as the player chose it in the PC Settings.
#ifndef PORT_INPUT_H
#define PORT_INPUT_H

#include "../../settings.h"
#include "../buttons.h"

#include <SDL3/SDL.h>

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
