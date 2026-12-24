#ifndef GAME_SAVE_CONFIG_FUNCS_H
#define GAME_SAVE_CONFIG_FUNCS_H

struct SaveConfig;

extern "C" {
void SaveConfig_SetDefaults(SaveConfig *saveConfig);
}

#endif
