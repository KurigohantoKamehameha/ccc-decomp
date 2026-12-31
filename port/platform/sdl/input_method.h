// Turns the input method for Japanese on and off by itself, on systems where the player would have to do it.
#ifndef PORT_INPUT_METHOD_H
#define PORT_INPUT_METHOD_H

#include <SDL3/SDL.h>

// Called on the window's thread after its text input has started. Stop gives the player their own keyboard back.
void InputMethod_Start(SDL_Window *window, int isJapanese);
void InputMethod_Stop(void);

#endif
