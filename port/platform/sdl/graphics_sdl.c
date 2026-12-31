#include "graphics_sdl.h"

#include "graphics_backend.h"
#include "../../settings.h"

#include <string.h>

#define SCREEN_HEIGHT 272
// Without a wish the picture fills screens up to this many times the size of the PSP's.
#define USUAL_MOST_SCALE 8

static const GraphicsBackend *s_Backend;

static const char *const s_Names[RENDERER_COUNT] = {
    [RENDERER_AUTOMATIC] = "automatic",
    [RENDERER_VULKAN] = "vulkan",
    [RENDERER_DIRECT3D12] = "direct3d12",
    [RENDERER_METAL] = "metal",
    [RENDERER_OPENGL] = "opengl",
    [RENDERER_SOFTWARE] = "software",
};

static void ChooseRenderer(const char *name)
{
    int i;
    for (i = 0; i < RENDERER_COUNT; i++) {
        if (!strcmp(name, s_Names[i]))
            Settings_Override(SETTING_RENDERER, i);
    }
}

void GraphicsSdl_ReadArguments(int argc, char **argv)
{
    int i;
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--low-power"))
            Settings_Override(SETTING_SAVES_POWER, 1);
    }
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--renderer"))
            ChooseRenderer(argv[i + 1]);
        else if (!strcmp(argv[i], "--scale"))
            Settings_Override(SETTING_SCALE, SDL_atoi(argv[i + 1]));
        else if (!strcmp(argv[i], "--rate"))
            Settings_Override(SETTING_RATE, SDL_atoi(argv[i + 1]));
    }
}

static int GetScale(SDL_Window *window)
{
    const SDL_DisplayMode *mode = window ? SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(window)) : 0;
    if (Settings_Get(SETTING_SCALE))
        return Settings_Get(SETTING_SCALE);
    if (!mode)
        return 1;
    return SDL_clamp((mode->h + SCREEN_HEIGHT - 1) / SCREEN_HEIGHT, 1, USUAL_MOST_SCALE);
}

static const GraphicsDevice *Try(const GraphicsBackend *backend, SDL_Window **window, const char *driver, int *scale)
{
    const GraphicsDevice *device = backend->open(window, driver, Settings_Get(SETTING_SAVES_POWER), scale);
    if (device)
        s_Backend = backend;
    return device;
}

const GraphicsDevice *GraphicsSdl_Open(SDL_Window **window, GraphicsOptions *options)
{
    const GraphicsDevice *device;
    const RendererKind kind = Settings_Get(SETTING_RENDERER);
    int *scale = &options->scale;
    *scale = GetScale(window ? *window : 0);
    options->isTest = !window;
    if (kind == RENDERER_SOFTWARE)
        return 0;
    if (kind == RENDERER_OPENGL)
        return Try(&g_GlBackend, window, 0, scale);
    if (kind != RENDERER_AUTOMATIC)
        return Try(&g_GpuBackend, window, s_Names[kind], scale);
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
