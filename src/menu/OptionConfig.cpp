#include "game/option_config.h"
#include "game/option_config_funcs.h"
#include "game/save.h"

OptionConfig *OptionConfig_Ctor(OptionConfig *config)
{
    config->messageSpeed = 2;
    config->voiceEnabled = 1;
    config->bgmVolume = 0xA;
    config->voiceVolume = 0xA;
    config->cameraReversed = 1;
    config->difficulty = 0;
    config->useSavedData = 0;
    return config;
}

void OptionConfig_Set(OptionConfig *config, int messageSpeed, int voiceEnabled, int bgmVolume, int voiceVolume,
    int cameraReversed, int difficulty, int useSavedData)
{
    config->messageSpeed = messageSpeed;
    config->voiceEnabled = (voiceEnabled != 0);
    config->bgmVolume = bgmVolume;
    config->voiceVolume = voiceVolume;
    config->cameraReversed = (cameraReversed != 0);
    config->difficulty = difficulty;
    config->useSavedData = (useSavedData != 0);
}

SaveConfig OptionConfig_ToSaveConfig(OptionConfig *config)
{
    SaveConfig save;
    save.messageSpeed = config->messageSpeed;
    save.voiceEnabled = config->voiceEnabled != 0;
    save.bgmVolume = config->bgmVolume;
    save.voiceVolume = config->voiceVolume;
    save.cameraReversed = config->cameraReversed != 0;
    save.difficulty = config->difficulty;
    save.useSavedData = config->useSavedData != 0;
    return save;
}
