#include "graphics_sdl.h"

#include "graphics_backend.h"
#include "../../settings.h"

#include <string.h>

#define SCREEN_STRIDE 512
#define SCREEN_HEIGHT 272
// Without a wish the picture fills screens up to this many times the size of the PSP's.
#define USUAL_MOST_SCALE 8
#define MOST_SCALE 16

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

static SDL_Window **s_Window;
static int s_MostScale = MOST_SCALE;

static int GetScale(int width, int height)
{
    SDL_Window *window = s_Window ? *s_Window : 0;
    const SDL_DisplayMode *mode = window ? SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(window)) : 0;
    int scale = Settings_Get(SETTING_SCALE);
    if (!scale)
        scale = mode ? SDL_clamp(((int)(mode->h * mode->pixel_density) + height - 1) / height, 1, USUAL_MOST_SCALE) : 1;
    // Twice the points in both directions, four of which become one on the screen
    if (Settings_Get(SETTING_SMOOTHS_EDGES))
        scale *= 2;
    return SDL_max(SDL_min(scale, s_MostScale * SCREEN_STRIDE / width), 1);
}

// Asking the system for the monitor every time would cost more than it is worth.
int GraphicsSdl_GetScale(int width, int height)
{
    static int version = -1;
    static SDL_DisplayID display;
    static int scale, lastWidth, lastHeight;
    const SDL_DisplayID now = s_Window && *s_Window ? SDL_GetDisplayForWindow(*s_Window) : 0;
    if (version != Settings_GetVersion() || display != now || width != lastWidth || height != lastHeight)
        scale = GetScale(width, height);
    lastWidth = width;
    lastHeight = height;
    version = Settings_GetVersion();
    display = now;
    return scale;
}

static const GraphicsDevice *Try(const GraphicsBackend *backend, SDL_Window **window, const char *driver, int *scale)
{
    const GraphicsDevice *device = backend->open(window, driver, Settings_Get(SETTING_SAVES_POWER), scale);
    if (device)
        s_Backend = backend;
    s_MostScale = *scale < s_MostScale ? *scale : s_MostScale;
    return device;
}

const GraphicsDevice *GraphicsSdl_Open(SDL_Window **window, GraphicsOptions *options)
{
    const GraphicsDevice *device;
    const RendererKind kind = Settings_Get(SETTING_RENDERER);
    int scale = MOST_SCALE;
    s_Window = window;
    options->isTest = !window;
    if (kind == RENDERER_SOFTWARE)
        return 0;
    if (kind == RENDERER_OPENGL)
        device = Try(&g_GlBackend, window, 0, &scale);
    else
        device = Try(&g_GpuBackend, window, kind == RENDERER_AUTOMATIC ? 0 : s_Names[kind], &scale);
    if (!device && kind == RENDERER_AUTOMATIC)
        device = Try(&g_GlBackend, window, 0, &scale);
    options->scale = GetScale(SCREEN_STRIDE, SCREEN_HEIGHT);
    return device;
}

void GraphicsSdl_Close(void)
{
    if (s_Backend)
        s_Backend->close();
    s_Backend = 0;
}

float GraphicsSdl_FitPicture(int width, int height, float pictureWidth, float pictureHeight)
{
    // The margin is a percentage of the screen on each side.
    const float share = 1 - Settings_Get(SETTING_MARGIN) / 50.0f;
    return SDL_min(width / pictureWidth, height / pictureHeight) * share;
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
