#include "window.h"

#include "sound_device.h"

#include "../../settings.h"
#include "../platform.h"
#include "icon_pixels.h"

#define MOST_MODES 64
#define SMALLEST_ICON 16

typedef struct Wish {
    SDL_Window *window;
    int kind;
    int monitor;
    int size;
} Wish;

static Wish s_Now;
static SDL_Surface *s_IconInUse;
static int s_LastFull = WINDOW_BORDERLESS;

// Halving a picture again and again keeps it smooth, which one big step does not.
static void AddSmallerIcons(SDL_Surface *icon)
{
    SDL_Surface *last = icon;
    while (last && last->w > SMALLEST_ICON && last->h > SMALLEST_ICON) {
        SDL_Surface *half = SDL_ScaleSurface(last, last->w / 2, last->h / 2, SDL_SCALEMODE_LINEAR);
        if (half)
            SDL_AddSurfaceAlternateImage(icon, half);
        // The icon keeps it from now on.
        SDL_DestroySurface(half);
        last = half;
    }
}

void Window_SetIcon(SDL_Window *window, const void *pixels, int size)
{
    SDL_Surface *given = SDL_CreateSurfaceFrom(size, size, SDL_PIXELFORMAT_RGBA32, (void *)pixels, size * 4);
    SDL_DestroySurface(s_IconInUse);
    s_IconInUse = SDL_DuplicateSurface(given);
    SDL_DestroySurface(given);
    if (s_IconInUse) {
        AddSmallerIcons(s_IconInUse);
        // Some systems have no icons, which is no harm.
        SDL_SetWindowIcon(window, s_IconInUse);
    }
}

void Window_SetOwnIcon(SDL_Window *window)
{
    Window_SetIcon(window, s_Icon, ICON_SIZE);
}

// The one with the given number, or the first when it is not connected any more.
static SDL_DisplayID GetMonitor(int number)
{
    int count = 0;
    SDL_DisplayID *monitors = SDL_GetDisplays(&count);
    const SDL_DisplayID monitor = !count ? 0 : monitors[number < count ? number : 0];
    SDL_free(monitors);
    return monitor;
}

static void LeaveFullScreen(SDL_Window *window, const Wish *wish)
{
    const int size = wish->size ? wish->size : WINDOW_START_WIDTH << 16 | WINDOW_START_HEIGHT;
    SDL_Rect room;
    SDL_SetWindowFullscreen(window, false);
    SDL_SyncWindow(window);
    if (wish->size != s_Now.size || s_Now.window != window) {
        int width = size >> 16;
        int height = size & 0xFFFF;
        // A window as large as the monitor or larger would have its edges outside.
        if (SDL_GetDisplayUsableBounds(GetMonitor(wish->monitor), &room) && (width > room.w || height > room.h)) {
            const float scale = SDL_min((float)room.w / width, (float)room.h / height) * 0.95f;
            width = (int)(width * scale);
            height = (int)(height * scale);
        }
        SDL_SetWindowSize(window, width, height);
    }
}

static void EnterFullScreen(SDL_Window *window, const Wish *wish)
{
    const SDL_DisplayID monitor = GetMonitor(wish->monitor);
    SDL_DisplayMode mode;
    int isFound = 0;
    if (wish->kind == WINDOW_FULL_SCREEN) {
        const SDL_DisplayMode *desktop = SDL_GetDesktopDisplayMode(monitor);
        const int width = wish->size ? wish->size >> 16 : desktop ? desktop->w : 0;
        const int height = wish->size ? wish->size & 0xFFFF : desktop ? desktop->h : 0;
        isFound = SDL_GetClosestFullscreenDisplayMode(monitor, width, height, 0, false, &mode);
    }
    // Without a mode of its own a full screen is a window without borders over everything.
    SDL_SetWindowFullscreenMode(window, isFound ? &mode : 0);
    SDL_SetWindowFullscreen(window, true);
}

void Window_Update(SDL_Window *window)
{
    static int version = -1;
    Wish wish;
    if (version == Settings_GetVersion() && window == s_Now.window)
        return;
    version = Settings_GetVersion();
    wish.window = window;
    wish.kind = Settings_Get(SETTING_WINDOW);
    wish.monitor = Settings_Get(SETTING_MONITOR);
    wish.size = Settings_Get(SETTING_SIZE);
    if (wish.window == s_Now.window && wish.kind == s_Now.kind && wish.monitor == s_Now.monitor && wish.size == s_Now.size)
        return;
    if (window != s_Now.window && s_IconInUse)
        SDL_SetWindowIcon(window, s_IconInUse);
    if (wish.kind != WINDOW_NORMAL)
        s_LastFull = wish.kind;
    if (wish.monitor != s_Now.monitor) {
        const int place = (int)SDL_WINDOWPOS_CENTERED_DISPLAY(GetMonitor(wish.monitor));
        SDL_SetWindowFullscreen(window, false);
        SDL_SyncWindow(window);
        SDL_SetWindowPosition(window, place, place);
    }
    if (wish.kind == WINDOW_NORMAL)
        LeaveFullScreen(window, &wish);
    else
        EnterFullScreen(window, &wish);
    s_Now = wish;
}

void Window_Toggle(void)
{
    Settings_Set(SETTING_WINDOW, Settings_Get(SETTING_WINDOW) == WINDOW_NORMAL ? s_LastFull : WINDOW_NORMAL);
    Settings_Save();
}

static int GetMonitorChoice(int index, int *value, char *name, int size)
{
    int count = 0;
    SDL_DisplayID *monitors = SDL_GetDisplays(&count);
    const int isThere = index < count;
    if (isThere) {
        *value = index;
        SDL_snprintf(name, size, "%d: %.12s", index + 1, SDL_GetDisplayName(monitors[index]));
    }
    SDL_free(monitors);
    return isThere;
}

// The sizes the monitor can show, the largest first, each one once. The menu shows no more than these at once.
#define MOST_SIZES 14

static int GetSizeChoice(int index, int *value, char *name, int size)
{
    const SDL_DisplayID monitor = GetMonitor(Settings_Get(SETTING_MONITOR));
    int count = 0;
    SDL_DisplayMode **modes = SDL_GetFullscreenDisplayModes(monitor, &count);
    int last = 0;
    int isThere = 0;
    int i;
    for (i = 0; i < count && !isThere && index < MOST_SIZES; i++) {
        const int packed = modes[i]->w << 16 | modes[i]->h;
        if (packed == last)
            continue;
        last = packed;
        if (index--)
            continue;
        *value = packed;
        SDL_snprintf(name, size, "%dx%d", modes[i]->w, modes[i]->h);
        isThere = 1;
    }
    SDL_free(modes);
    return isThere;
}

static int GetRendererChoice(int index, int *value, char *name, int size)
{
    static const struct {
        RendererKind kind;
        const char *driver;
        const char *name;
    } all[] = {{RENDERER_VULKAN, "vulkan", "Vulkan"}, {RENDERER_DIRECT3D12, "direct3d12", "Direct3D 12"}, {RENDERER_METAL, "metal", "Metal"}};
    unsigned int i;
    int k;
    for (i = 0; i < SDL_arraysize(all); i++) {
        for (k = 0; k < SDL_GetNumGPUDrivers(); k++) {
            if (SDL_strcmp(SDL_GetGPUDriver(k), all[i].driver) || index--)
                continue;
            *value = all[i].kind;
            SDL_strlcpy(name, all[i].name, size);
            return 1;
        }
    }
    if (index > 1)
        return 0;
    *value = index ? RENDERER_SOFTWARE : RENDERER_OPENGL;
    SDL_strlcpy(name, index ? "Software" : "OpenGL", size);
    return 1;
}

int Platform_GetChoice(int setting, int index, int *value, char *name, int size)
{
    switch (setting) {
    case SETTING_MONITOR:
        return GetMonitorChoice(index, value, name, size);
    case SETTING_SIZE:
        return GetSizeChoice(index, value, name, size);
    case SETTING_RENDERER:
        return GetRendererChoice(index, value, name, size);
    case SETTING_SOUND_DEVICE:
        return Sound_GetDeviceChoice(index, value, name, size);
    }
    return 0;
}
