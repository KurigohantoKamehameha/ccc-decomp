// The window as the player wants it in the PC Settings.
#ifndef PORT_WINDOW_H
#define PORT_WINDOW_H

#include <SDL3/SDL.h>

#define WINDOW_START_WIDTH 960
#define WINDOW_START_HEIGHT 544
#ifdef __APPLE__
// Without a wish macOS enlarges a small picture on its sharpest screens.
#define WINDOW_FLAGS (SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY)
#else
#define WINDOW_FLAGS SDL_WINDOW_RESIZABLE
#endif

// The small picture in its title bar and on the taskbar, a square with red in the lowest byte. A new window gets it too.
void Window_SetIcon(SDL_Window *window, const void *pixels, int size);
// The one that tools/make_icon.py draws
void Window_SetOwnIcon(SDL_Window *window);
// Called for every picture; does something only after a change of the settings. The window can also be a new one.
void Window_Update(SDL_Window *window);
// Changes between the window and the full screen that was used last.
void Window_Toggle(void);

#endif
