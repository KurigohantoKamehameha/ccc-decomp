#include "settings.h"

#include "language.h"
#include "platform/platform.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "settings.ini"
#define NEW_FILE_NAME "settings.new"
#define GAMMA_STEP 0.15f
#define MAX_FILE 8192
// Goes up whenever the usual keys change
#define KEY_LAYOUT 1
#define MOST_KEY 511
#define MOST_BUTTON 127

typedef struct Setting {
    const char *name;
    int usual;
    int least, most;
} Setting;

static const Setting s_Settings[SETTING_COUNT] = {
    // One of language.h
    [SETTING_LANGUAGE] = {"language", LANGUAGE_JAPANESE, LANGUAGE_JAPANESE, LANGUAGE_COUNT - 1},
    [SETTING_TELLS_UPDATES] = {"tells about updates", 1, 0, 1},
    [SETTING_WINDOW] = {"window", WINDOW_NORMAL, WINDOW_NORMAL, WINDOW_FULL_SCREEN},
    [SETTING_MONITOR] = {"monitor", 0, 0, 15},
    // Width * 65536 + height, or 0 for the one that suits
    [SETTING_SIZE] = {"size", 0, 0, 0x7FFFFFFF},
    [SETTING_VSYNC] = {"vsync", 1, 0, 1},
    [SETTING_RENDERER] = {"renderer", RENDERER_AUTOMATIC, 0, RENDERER_COUNT - 1},
    [SETTING_SAVES_POWER] = {"saves power", 0, 0, 1},
    // Times the PSP's points in both directions, or 0 for as many as the monitor has
    [SETTING_SCALE] = {"scale", 0, 0, 16},
    [SETTING_TEXTURE_PACK] = {"texture pack", 1, 0, 1},
    [SETTING_RATE] = {"pictures per second", 60, 30, 60},
    [SETTING_SHOWS_RATE] = {"shows rate", 0, 0, 1},
    [SETTING_VOLUME] = {"volume", 10, 0, 10},
    [SETTING_IS_QUIET_BEHIND] = {"quiet in background", 0, 0, 1},
    [SETTING_VIBRATION] = {"vibration", 10, 0, 10},
    // Hundredths of the way of a stick
    [SETTING_DEAD_ZONE] = {"dead zone", 10, 0, 50},
    [SETTING_SWAPS_CONFIRM] = {"swaps confirm", 0, 0, 1},
    [SETTING_LIGHT] = {"light", 1, 0, 1},
    [SETTING_TOUCHPAD] = {"touchpad", 1, 0, 1},
    [SETTING_TRIGGERS] = {"triggers push back", 1, 0, 1},
    [SETTING_HAPTICS] = {"haptic feedback", 1, 0, 1},
    [SETTING_MOTION] = {"camera follows gamepad", 0, 0, 1},
    [SETTING_WAITS_BEHIND] = {"waits in background", 0, 0, 1},
    [SETTING_READS_ALONE] = {"auto mode", 0, 0, 1},
    [SETTING_AUTOSAVES] = {"autosave", 1, 0, 1},
    [SETTING_BRIGHTNESS] = {"brightness", 5, 0, 10},
    [SETTING_SMOOTHS_EDGES] = {"smooth edges", 0, 0, 1},
    [SETTING_SHARPENS] = {"sharp 2d", 0, 0, 1},
    [SETTING_REDRAWS_MOVIES] = {"redrawn movies", 0, 0, 1},
    [SETTING_SMOOTHS_DISTANCE] = {"smooth distance", 0, 0, 1},
    [SETTING_PRESET] = {"preset", PRESET_HIGH, PRESET_OWN, PRESET_ULTRA},
    [SETTING_MOVIE_VOLUME] = {"movie volume", 10, 0, 10},
    // Made from the name of the device, or 0 for the one the system uses
    [SETTING_SOUND_DEVICE] = {"sound device", 0, 0, 0x7FFFFFFF},
    [SETTING_SHAPE] = {"aspect ratio", SHAPE_ORIGINAL, SHAPE_ORIGINAL, 4000},
    // Percent of the screen on each side that a television cuts off
    [SETTING_MARGIN] = {"margin", 0, 0, 10},
    [SETTING_PLAIN_FRAME] = {"plain frame", 0, 0, 1},
    [SETTING_WAS_ASKED] = {"asked about aspect ratio", 0, 0, 1},
    [SETTING_CAMERA] = {"camera", CAMERA_CONTROL_STICK_AND_MOUSE, CAMERA_CONTROL_BUTTONS, CAMERA_CONTROL_STICK_AND_MOUSE},
    [SETTING_CAMERA_TURN] = {"camera turn", 5, 1, 10},
    [SETTING_CAMERA_TILT] = {"camera tilt", 5, 1, 10},
    [SETTING_CAMERA_UPSIDE_DOWN] = {"camera upside down", 0, 0, 1},
    [SETTING_CALMS_SHAKES] = {"calm shakes", 0, 0, 1},
    [SETTING_CALMS_FLASHES] = {"calm flashes", 0, 0, 1},
    [SETTING_SYMBOLS] = {"button symbols", SYMBOLS_AUTOMATIC, SYMBOLS_AUTOMATIC, SYMBOLS_KEYBOARD},
    [SETTING_KEY_LAYOUT] = {"key layout", KEY_LAYOUT, 0, KEY_LAYOUT},
    [SETTING_KEYS + INPUT_UP] = {"key up", 82, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_DOWN] = {"key down", 81, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_LEFT] = {"key left", 80, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_RIGHT] = {"key right", 79, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_CIRCLE] = {"key circle", 44, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_CROSS] = {"key cross", 6, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_SQUARE] = {"key square", 21, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_TRIANGLE] = {"key triangle", 43, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_L] = {"key l", 20, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_R] = {"key r", 8, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_START] = {"key start", 40, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_SELECT] = {"key select", 16, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_FAST] = {"key fast", 9, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_AUTO] = {"key auto", 23, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_QUICK_SAVE] = {"key quick save", 62, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_QUICK_LOAD] = {"key quick load", 66, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_HIDE] = {"key hide", 11, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_PHOTO] = {"key photo", 19, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_STICK_UP] = {"key stick up", 26, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_STICK_DOWN] = {"key stick down", 22, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_STICK_LEFT] = {"key stick left", 4, 0, MOST_KEY},
    [SETTING_KEYS + INPUT_STICK_RIGHT] = {"key stick right", 7, 0, MOST_KEY},
    // One more than the numbers of SDL, whose list has the four buttons, then back, guide, start and so on
    [SETTING_BUTTONS + INPUT_UP] = {"button up", 12, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_DOWN] = {"button down", 13, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_LEFT] = {"button left", 14, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_RIGHT] = {"button right", 15, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_CIRCLE] = {"button circle", 2, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_CROSS] = {"button cross", 1, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_SQUARE] = {"button square", 3, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_TRIANGLE] = {"button triangle", 4, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_L] = {"button l", 10, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_R] = {"button r", 11, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_START] = {"button start", 7, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_SELECT] = {"button select", 5, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_FAST] = {"button fast", 102, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_AUTO] = {"button auto", 101, 0, MOST_BUTTON},
    // On no button, because a wrong press would cost the last quick save
    [SETTING_BUTTONS + INPUT_QUICK_SAVE] = {"button quick save", 0, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_QUICK_LOAD] = {"button quick load", 0, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_HIDE] = {"button hide", 8, 0, MOST_BUTTON},
    [SETTING_BUTTONS + INPUT_PHOTO] = {"button photo", 9, 0, MOST_BUTTON},
};

typedef struct Value {
    int chosen;
    int isOverridden;
    int now;
} Value;

static Value s_Values[SETTING_COUNT];
static int s_Version;
static int s_IsChanged;

static int Fit(SettingId id, int value)
{
    const Setting *setting = &s_Settings[id];
    return value < setting->least ? setting->least : value > setting->most ? setting->most : value;
}

static void ReadLine(const char *line)
{
    const char *sign = strchr(line, '=');
    const char *end = sign;
    int i;
    // Players who write into the file may put spaces around the sign.
    while (end > line && end[-1] == ' ')
        end--;
    for (i = 0; sign && i < SETTING_COUNT; i++) {
        const size_t length = strlen(s_Settings[i].name);
        if (length == (size_t)(end - line) && !memcmp(line, s_Settings[i].name, length))
            s_Values[i].chosen = Fit(i, atoi(sign + 1));
    }
}

// Keys nobody has changed get what is usual now.
static void RenewKeys(void)
{
    static const struct {
        SettingId id;
        int key;
    } old[] = {{SETTING_KEYS + INPUT_CIRCLE, 15}, {SETTING_KEYS + INPUT_CROSS, 14}, {SETTING_KEYS + INPUT_SQUARE, 13},
        {SETTING_KEYS + INPUT_TRIANGLE, 12}, {SETTING_KEYS + INPUT_SELECT, 42}, {SETTING_KEYS + INPUT_FAST, 224}};
    size_t i;
    int k;
    if (s_Values[SETTING_KEY_LAYOUT].chosen == KEY_LAYOUT)
        return;
    for (i = 0; i < sizeof(old) / sizeof(old[0]); i++) {
        const int key = s_Settings[old[i].id].usual;
        int isFree = s_Values[old[i].id].chosen == old[i].key;
        for (k = 0; k < INPUT_COUNT; k++)
            isFree &= s_Values[SETTING_KEYS + k].chosen != key;
        if (isFree)
            s_Values[old[i].id].chosen = key;
    }
    s_Values[SETTING_KEY_LAYOUT].chosen = KEY_LAYOUT;
    s_IsChanged = 1;
}

void Settings_Load(void)
{
    static char text[MAX_FILE];
    PlatformFile *file = Platform_Open(PLATFORM_FOLDER_SAVE, FILE_NAME, 0);
    char *line;
    int i, size;
    for (i = 0; i < SETTING_COUNT; i++)
        s_Values[i].chosen = s_Settings[i].usual;
    if (file) {
        size = Platform_ReadAt(file, 0, text, sizeof(text) - 1);
        text[size < 0 ? 0 : size] = 0;
        Platform_Close(file);
        s_Values[SETTING_KEY_LAYOUT].chosen = 0;
        for (line = strtok(text, "\r\n"); line; line = strtok(0, "\r\n"))
            ReadLine(line);
        RenewKeys();
    }
    for (i = 0; i < SETTING_COUNT; i++)
        s_Values[i].now = s_Values[i].chosen;
}

void Settings_Save(void)
{
    char line[64];
    PlatformFile *file;
    int isFine = 1;
    int i;
    if (!s_IsChanged)
        return;
    file = Platform_Open(PLATFORM_FOLDER_SAVE, NEW_FILE_NAME, 1);
    if (!file)
        return;
    for (i = 0; i < SETTING_COUNT; i++) {
        const int length = snprintf(line, sizeof(line), "%s=%d\n", s_Settings[i].name, s_Values[i].chosen);
        isFine &= Platform_Write(file, line, length) == length;
    }
    isFine &= Platform_Close(file);
    // The old file stays until the new one is complete.
    if (isFine && Platform_Rename(PLATFORM_FOLDER_SAVE, NEW_FILE_NAME, FILE_NAME))
        s_IsChanged = 0;
}

int Settings_Get(SettingId id)
{
    return s_Values[id].now;
}

int Settings_GetDefault(SettingId id)
{
    return s_Settings[id].usual;
}

const char *Settings_GetName(SettingId id)
{
    return s_Settings[id].name;
}

void Settings_Set(SettingId id, int value)
{
    value = Fit(id, value);
    if (s_Values[id].now == value && !s_Values[id].isOverridden)
        return;
    s_Values[id].now = s_Values[id].chosen = value;
    s_Values[id].isOverridden = 0;
    s_IsChanged = 1;
    s_Version++;
}

void Settings_Override(SettingId id, int value)
{
    s_Values[id].now = Fit(id, value);
    s_Values[id].isOverridden = 1;
    s_Version++;
}

int Settings_GetVersion(void)
{
    return s_Version;
}

float Settings_GetGamma(void)
{
    return powf(2.0f, (Settings_GetDefault(SETTING_BRIGHTNESS) - Settings_Get(SETTING_BRIGHTNESS)) * GAMMA_STEP);
}
