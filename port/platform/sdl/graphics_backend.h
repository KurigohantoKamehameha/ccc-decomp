// The two ways to a graphics card that graphics_sdl.c chooses from.
#ifndef PORT_GRAPHICS_BACKEND_H
#define PORT_GRAPHICS_BACKEND_H

#include "../graphics.h"

#include <SDL3/SDL.h>

typedef struct GraphicsBackend {
    // Without a window finished pictures go to Platform_Present. May replace the window and lower the largest scale. Returns 0 when this
    // computer cannot do it.
    const GraphicsDevice *(*open)(SDL_Window **window, const char *driver, int savesPower, int *mostScale);
    void (*close)(void);
    void (*update)(int isWindowOld);
    uint32_t *(*readShown)(int *width, int *height);
} GraphicsBackend;

// For their devices
int GraphicsSdl_GetScale(int width, int height);

extern const GraphicsBackend g_GpuBackend;
extern const GraphicsBackend g_GlBackend;

#endif
