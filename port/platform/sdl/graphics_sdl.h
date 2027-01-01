// Chooses the way to the graphics card.
#ifndef PORT_GRAPHICS_SDL_H
#define PORT_GRAPHICS_SDL_H

#include "../graphics.h"

#include <SDL3/SDL.h>

// Wishes that replace the settings for this run: --renderer automatic, vulkan, direct3d12, opengl or software, and --scale N for N times the points of the PSP's screen.
// --rate 30 or 60 is the number of pictures per second. --low-power takes the power-saving chip of computers with two.
void GraphicsSdl_ReadArguments(int argc, char **argv);
// Without a window finished pictures go to Platform_Present. The window may be replaced by another one. Returns 0 for the
// software renderer, which is also the answer when this computer has nothing suitable.
const GraphicsDevice *GraphicsSdl_Open(SDL_Window **window, GraphicsOptions *options);
void GraphicsSdl_Close(void);
// The graphics card cannot keep up with the pictures, so the next ones get smaller where the program chose their size.
void GraphicsSdl_TellSlow(void);
// Puts the newest picture into the window, if there is one. Windows belong to the first thread of a program.
void GraphicsSdl_Update(int isWindowOld);
// How much larger the picture is shown so that it fits, with the margin for televisions. It always is in the middle.
float GraphicsSdl_FitPicture(int width, int height, float pictureWidth, float pictureHeight);
// The picture on the screen; the caller frees it with SDL_free.
uint32_t *GraphicsSdl_ReadShown(int *width, int *height);

#endif
