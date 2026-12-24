#ifndef GAME_SAVE_CONFIG_FUNCS_H
#define GAME_SAVE_CONFIG_FUNCS_H

typedef struct SaveConfig SaveConfig;

#ifdef __cplusplus
extern "C" {
#endif
void SaveConfig_SetDefaults(SaveConfig *saveConfig);
#ifdef __cplusplus
}
#endif

#endif
