#include "graphics_sdl.h"

#include "graphics_backend.h"

#include <string.h>

#define SCREEN_HEIGHT 272
#define MOST_SCALE 16
#define MOST_RATE 240
#define USUAL_RATE 60
// Without a wish the picture fills screens up to this many times the size of the PSP's.
#define USUAL_MOST_SCALE 8

static const char *s_Wish = "automatic";
static int s_WishedScale;
static int s_WishedRate;
static int s_SavesPower;
static const GraphicsBackend *s_Backend;

void GraphicsSdl_ReadArguments(int argc, char **argv, const char *usual)
{
    int i;
    s_Wish = usual;
    for (i = 1; i < argc; i++)
        s_SavesPower |= !strcmp(argv[i], "--low-power");
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--renderer"))
            s_Wish = argv[i + 1];
        else if (!strcmp(argv[i], "--scale"))
            s_WishedScale = SDL_clamp(SDL_atoi(argv[i + 1]), 0, MOST_SCALE);
        else if (!strcmp(argv[i], "--rate"))
            s_WishedRate = SDL_atoi(argv[i + 1]);
    }
}

static int GetScale(SDL_Window *window)
{
    const SDL_DisplayMode *mode = window ? SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(window)) : 0;
    if (s_WishedScale)
        return s_WishedScale;
    if (!mode)
        return 1;
    return SDL_clamp((mode->h + SCREEN_HEIGHT - 1) / SCREEN_HEIGHT, 1, USUAL_MOST_SCALE);
}

static const GraphicsDevice *Try(const GraphicsBackend *backend, SDL_Window **window, const char *driver, int *scale)
{
    const GraphicsDevice *device = backend->open(window, driver, s_SavesPower, scale);
    if (device)
        s_Backend = backend;
    return device;
}

const GraphicsDevice *GraphicsSdl_Open(SDL_Window **window, GraphicsOptions *options)
{
    const GraphicsDevice *device;
    int *scale = &options->scale;
    *scale = GetScale(window ? *window : 0);
    options->rate = s_WishedRate ? s_WishedRate : window ? USUAL_RATE : 30;
    options->rate = options->rate < 60 ? 30 : SDL_min(options->rate / 60 * 60, MOST_RATE);
    options->isTest = !window;
    if (!strcmp(s_Wish, "software"))
        return 0;
    if (!strcmp(s_Wish, "opengl"))
        return Try(&g_GlBackend, window, 0, scale);
    if (strcmp(s_Wish, "automatic"))
        return Try(&g_GpuBackend, window, s_Wish, scale);
    device = Try(&g_GpuBackend, window, 0, scale);
    return device ? device : Try(&g_GlBackend, window, 0, scale);
}

void GraphicsSdl_Close(void)
{
    if (s_Backend)
        s_Backend->close();
    s_Backend = 0;
}

void GraphicsSdl_Update(int isWindowOld)
{
    if (s_Backend)
        s_Backend->update(isWindowOld);
}

uint32_t *GraphicsSdl_ReadShown(int *width, int *height)
{
    return s_Backend ? s_Backend->readShown(width, height) : 0;
}
