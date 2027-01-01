// What the player chose in the PC Settings. They are kept as text in the save folder and can change at any time while the game
// runs, so whatever depends on one asks again instead of keeping it.
#ifndef PORT_SETTINGS_H
#define PORT_SETTINGS_H

#ifdef __cplusplus
extern "C" {
#endif

// What a key or a button of the gamepad can do.
typedef enum InputAction {
    INPUT_UP,
    INPUT_DOWN,
    INPUT_LEFT,
    INPUT_RIGHT,
    INPUT_CIRCLE,
    INPUT_CROSS,
    INPUT_SQUARE,
    INPUT_TRIANGLE,
    INPUT_L,
    INPUT_R,
    INPUT_START,
    INPUT_SELECT,
    INPUT_FAST,
    INPUT_AUTO,
    INPUT_QUICK_SAVE,
    INPUT_QUICK_LOAD,
    INPUT_HIDE,
    INPUT_PHOTO,
    INPUT_BUTTON_COUNT,
    INPUT_STICK_UP = INPUT_BUTTON_COUNT,
    INPUT_STICK_DOWN,
    INPUT_STICK_LEFT,
    INPUT_STICK_RIGHT,
    INPUT_COUNT
} InputAction;

// The shape of the picture; other values are its width in thousandths of the height.
#define SHAPE_ORIGINAL 0
#define SHAPE_AUTOMATIC 1

typedef enum CameraControl {
    CAMERA_CONTROL_BUTTONS,
    CAMERA_CONTROL_STICK,
    CAMERA_CONTROL_STICK_AND_MOUSE
} CameraControl;

// Several options at once. The first one means that they were chosen one by one.
typedef enum PresetKind {
    PRESET_OWN,
    PRESET_LOW,
    PRESET_MEDIUM,
    PRESET_HIGH,
    PRESET_ULTRA
} PresetKind;

// Whose buttons the pictures of the game show
typedef enum SymbolKind {
    SYMBOLS_AUTOMATIC,
    SYMBOLS_PLAYSTATION,
    SYMBOLS_XBOX,
    SYMBOLS_KEYBOARD
} SymbolKind;

typedef enum SettingId {
    SETTING_LANGUAGE,
    SETTING_TELLS_UPDATES,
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
    SETTING_LIGHT,
    SETTING_TOUCHPAD,
    SETTING_TRIGGERS,
    SETTING_HAPTICS,
    SETTING_MOTION,
    SETTING_WAITS_BEHIND,
    SETTING_READS_ALONE,
    SETTING_AUTOSAVES,
    SETTING_BRIGHTNESS,
    SETTING_SMOOTHS_EDGES,
    SETTING_SMOOTHS_DISTANCE,
    SETTING_PRESET,
    SETTING_SHARPENS,
    SETTING_REDRAWS_MOVIES,
    SETTING_MOVIE_VOLUME,
    SETTING_SOUND_DEVICE,
    SETTING_SHAPE,
    SETTING_PLAIN_FRAME,
    SETTING_MARGIN,
    // Not a row of the PC Settings. The question about the aspect ratio only comes once.
    SETTING_WAS_ASKED,
    SETTING_CAMERA,
    SETTING_CAMERA_TURN,
    SETTING_CAMERA_TILT,
    SETTING_CAMERA_UPSIDE_DOWN,
    SETTING_CALMS_SHAKES,
    SETTING_CALMS_FLASHES,
    SETTING_SYMBOLS,
    // Not a row either: which set of usual keys the file was written with
    SETTING_KEY_LAYOUT,
    // One for each InputAction: the number of the key on every keyboard for USB, and the platform's number of the button.
    // 0 is for none.
    SETTING_KEYS,
    SETTING_BUTTONS = SETTING_KEYS + INPUT_COUNT,
    SETTING_COUNT = SETTING_BUTTONS + INPUT_BUTTON_COUNT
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
const char *Settings_GetName(SettingId id);
void Settings_Set(SettingId id, int value);
// For this run only: a wish given when the program was started. It lasts until the player chooses something else.
void Settings_Override(SettingId id, int value);
// Another number after every change.
int Settings_GetVersion(void);
// The brightness as an exponent for colours from 0 to 1
float Settings_GetGamma(void);

#ifdef __cplusplus
}
#endif

#endif
