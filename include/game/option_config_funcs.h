#ifndef GAME_OPTION_CONFIG_FUNCS_H
#define GAME_OPTION_CONFIG_FUNCS_H

typedef struct OptionConfig OptionConfig;
typedef struct SaveConfig SaveConfig;

#ifdef __cplusplus
extern "C" {
#endif
OptionConfig *OptionConfig_Ctor(OptionConfig *config);
void OptionConfig_Set(OptionConfig *config, int messageSpeed, int voiceEnabled, int bgmVolume, int voiceVolume, int cameraReversed, int difficulty, int useSavedData);
SaveConfig OptionConfig_ToSaveConfig(OptionConfig *config);
#ifdef __cplusplus
}
#endif

#endif
