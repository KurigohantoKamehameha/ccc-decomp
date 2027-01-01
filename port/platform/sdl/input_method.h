// Turns the input method for Japanese or Chinese on and off by itself, on systems where the player would have to do it.
#ifndef PORT_INPUT_METHOD_H
#define PORT_INPUT_METHOD_H

#include "../platform.h"

#include <SDL3/SDL.h>

// Called on the window's thread after its text input has started. Stop gives the player their own keyboard back.
void InputMethod_Start(SDL_Window *window, PlatformTyping typing);
void InputMethod_Stop(void);

#endif
