#include "game/option_config.h"
#include "game/option_config_funcs.h"

void OptionConfig_Set(OptionConfig *config, int messageSpeed, int voiceEnabled, int bgmVolume, int voiceVolume, int p5, int difficulty, int p7)
{
    config->messageSpeed = messageSpeed;
    config->voiceEnabled = (voiceEnabled != 0);
    config->bgmVolume = bgmVolume;
    config->voiceVolume = voiceVolume;
    config->cameraReversed = (p5 != 0);
    config->difficulty = difficulty;
    config->useSavedData = (p7 != 0);
}
