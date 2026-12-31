// What the player chose in the PC Settings. They are kept as text in the save folder and can change at any time while the game
// runs, so whatever depends on one asks again instead of keeping it.
#ifndef PORT_SETTINGS_H
#define PORT_SETTINGS_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum SettingId {
    SETTING_WINDOW,
    SETTING_MONITOR,
    SETTING_SIZE,
    SETTING_VSYNC,
    SETTING_RENDERER,
    SETTING_SAVES_POWER,
    SETTING_SCALE,
    SETTING_TEXTURE_PACK,
    SETTING_RATE,
    SETTING_SHOWS_RATE,
    SETTING_VOLUME,
    SETTING_IS_QUIET_BEHIND,
    SETTING_VIBRATION,
    SETTING_DEAD_ZONE,
    SETTING_SWAPS_CONFIRM,
    SETTING_WAITS_BEHIND,
    SETTING_COUNT
} SettingId;

typedef enum WindowKind {
    WINDOW_NORMAL,
    WINDOW_BORDERLESS,
    WINDOW_FULL_SCREEN
} WindowKind;

typedef enum RendererKind {
    RENDERER_AUTOMATIC,
    RENDERER_VULKAN,
    RENDERER_DIRECT3D12,
    RENDERER_METAL,
    RENDERER_OPENGL,
    RENDERER_SOFTWARE,
    RENDERER_COUNT
} RendererKind;

// Reads the file. Without one everything has its default.
void Settings_Load(void);
// Writes the file, if something has changed since.
void Settings_Save(void);
int Settings_Get(SettingId id);
int Settings_GetDefault(SettingId id);
void Settings_Set(SettingId id, int value);
// For this run only: a wish given when the program was started. It lasts until the player chooses something else.
void Settings_Override(SettingId id, int value);
// Another number after every change.
int Settings_GetVersion(void);

#ifdef __cplusplus
}
#endif

#endif
