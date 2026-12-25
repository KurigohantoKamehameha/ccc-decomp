#include "game/save.h"
#include "game/save_config_funcs.h"

extern "C" {
extern void SaveConfig_SetDefaults(SaveConfig *saveConfig)
{
    volatile unsigned int new_var;
    unsigned long new_var2;
    int new_var3;
    new_var2 = 10;
    new_var3 = 1;
    new_var = new_var3;
    saveConfig->messageSpeed = 2;
    saveConfig->voiceEnabled = new_var3;
    saveConfig->bgmVolume = 7;
    saveConfig->voiceVolume = new_var2;
    saveConfig->cameraReversed = 0;
    saveConfig->difficulty = new_var;
    saveConfig->useSavedData = 0;
}
}
