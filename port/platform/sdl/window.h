// The window as the player wants it in the PC Settings.
#ifndef PORT_WINDOW_H
#define PORT_WINDOW_H

#include <SDL3/SDL.h>

#define WINDOW_START_WIDTH 960
#define WINDOW_START_HEIGHT 544

// Called for every picture; does something only after a change of the settings. The window can also be a new one.
void Window_Update(SDL_Window *window);
// Changes between the window and the full screen that was used last.
void Window_Toggle(void);

#endif
