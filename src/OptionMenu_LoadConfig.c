#include "game/funcs.h"
#include "game/save.h"

typedef struct {
    int first;
    int second;
} MessageSpeedRates;

typedef struct {
    char pad00[0x874];
    char controls[0x24];
    MessageSpeedRates rates[4];
    char pad8B8[4];
    SaveConfig defaults;
    SaveConfig current;
} ConfigScreen;

extern void *memset(void *, int, unsigned int);
extern void SaveConfig_SetDefaults(SaveConfig *);
extern void OptionConfig_Set(void *, int, int, int, int, int, int, int);

void OptionMenu_LoadConfig(ConfigScreen *screen)
{
    int saved = g_Save.config.messageSpeed;
    memset(screen->rates, 0, sizeof(screen->rates));
    int i;
    for (i = 0; i < 4; ++i) {
        g_Save.config.messageSpeed = i;
        MessageSpeed_GetRates(&screen->rates[i].first, &screen->rates[i].second);
    }
    g_Save.config.messageSpeed = saved;
    screen->current = g_Save.config;
    SaveConfig defaults;
    SaveConfig_SetDefaults(&defaults);
    screen->defaults = defaults;
    OptionConfig_Set(screen->controls, screen->current.messageSpeed, screen->current.voiceEnabled,
                  screen->current.bgmVolume, screen->current.voiceVolume, screen->current.cameraReversed,
                  screen->current.difficulty, screen->current.useSavedData);
}
