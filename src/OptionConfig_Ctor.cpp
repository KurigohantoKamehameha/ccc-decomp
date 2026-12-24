#include "game/option_config.h"

extern "C" OptionConfig *OptionConfig_Ctor(OptionConfig *config)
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
