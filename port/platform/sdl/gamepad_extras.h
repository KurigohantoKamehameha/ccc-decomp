// What only some gamepads can do, such as those of the PlayStation 4 and 5: a coloured light, a touchpad, a sense for being turned, and
// triggers that push back. Without them, or when the player has switched a part off, nothing here does anything.
#ifndef PORT_GAMEPAD_EXTRAS_H
#define PORT_GAMEPAD_EXTRAS_H

#include <SDL3/SDL.h>

// Called for every new gamepad, and with 0 when there is none any more.
void GamepadExtras_Open(SDL_Gamepad *gamepad);
// Called again and again by the thread of the window.
void GamepadExtras_Update(void);
// Gives the triggers and the light back.
void GamepadExtras_Close(void);
// The way of a finger on the touchpad, in parts of its size. Returns 0 for all other events.
int GamepadExtras_ReadFinger(const SDL_Event *event, float *x, float *y);
// How far the player has turned the whole gamepad, in degrees to the right and down. Returns 0 for all other events.
int GamepadExtras_ReadTurn(const SDL_Event *event, float *x, float *y);

#endif
