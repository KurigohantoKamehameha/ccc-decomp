#ifndef GAME_OPTION_CONFIG_FUNCS_H
#define GAME_OPTION_CONFIG_FUNCS_H

struct OptionConfig;

extern "C" {
OptionConfig *OptionConfig_Ctor(OptionConfig *config);
void OptionConfig_Set(OptionConfig *config, int messageSpeed, int voiceEnabled, int bgmVolume, int voiceVolume, int p5, int difficulty, int p7);
void OptionConfig_ToSaveConfig(OptionConfig *optionConfig, void *inArg);
}

#endif
