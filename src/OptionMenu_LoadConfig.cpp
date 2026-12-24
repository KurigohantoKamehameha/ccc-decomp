#include "game/funcs.h"
#include "game/save.h"
struct OptionMenu;

extern "C" {
typedef struct MessageSpeedRates
{
    int first;
    int second;
} MessageSpeedRates;

typedef struct ConfigScreen
{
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

void OptionMenu_LoadConfig(OptionMenu *screen)
{
    int saved = g_Save.config.messageSpeed;
    memset(((ConfigScreen *)screen)->rates, 0, sizeof(((ConfigScreen *)screen)->rates));
    int i;
    for (i = 0; i < 4; ++i) {
        g_Save.config.messageSpeed = i;
        MessageSpeed_GetRates(&((ConfigScreen *)screen)->rates[i].first, &((ConfigScreen *)screen)->rates[i].second);
    }
    g_Save.config.messageSpeed = saved;
    ((ConfigScreen *)screen)->current = g_Save.config;
    SaveConfig defaults;
    SaveConfig_SetDefaults(&defaults);
    ((ConfigScreen *)screen)->defaults = defaults;
    OptionConfig_Set(((ConfigScreen *)screen)->controls, ((ConfigScreen *)screen)->current.messageSpeed, ((ConfigScreen *)screen)->current.voiceEnabled,
        ((ConfigScreen *)screen)->current.bgmVolume, ((ConfigScreen *)screen)->current.voiceVolume, ((ConfigScreen *)screen)->current.cameraReversed,
        ((ConfigScreen *)screen)->current.difficulty, ((ConfigScreen *)screen)->current.useSavedData);
}
}
