#include "settings.h"

#include "platform/platform.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "settings.ini"
#define NEW_FILE_NAME "settings.new"
#define MAX_FILE 8192

typedef struct Setting {
    const char *name;
    int usual;
    int least, most;
} Setting;

static const Setting s_Settings[SETTING_COUNT] = {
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
    [SETTING_RATE] = {"pictures per second", 60, 30, 240},
    [SETTING_SHOWS_RATE] = {"shows rate", 0, 0, 1},
    [SETTING_VOLUME] = {"volume", 10, 0, 10},
    [SETTING_IS_QUIET_BEHIND] = {"quiet in background", 0, 0, 1},
    [SETTING_VIBRATION] = {"vibration", 10, 0, 10},
    // Hundredths of the way of a stick
    [SETTING_DEAD_ZONE] = {"dead zone", 10, 0, 50},
    [SETTING_SWAPS_CONFIRM] = {"swaps confirm", 0, 0, 1},
    [SETTING_WAITS_BEHIND] = {"waits in background", 0, 0, 1},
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
    int i;
    for (i = 0; sign && i < SETTING_COUNT; i++) {
        const size_t length = strlen(s_Settings[i].name);
        if (length == (size_t)(sign - line) && !memcmp(line, s_Settings[i].name, length))
            s_Values[i].chosen = Fit(i, atoi(sign + 1));
    }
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
        for (line = strtok(text, "\r\n"); line; line = strtok(0, "\r\n"))
            ReadLine(line);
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
