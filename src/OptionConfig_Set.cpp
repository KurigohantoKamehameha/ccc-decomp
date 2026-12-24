#include "game/option_config.h"

extern "C" void OptionConfig_Set(OptionConfig *config, int messageSpeed, int voiceEnabled, int bgmVolume, int voiceVolume, int p5, int difficulty, int p7)
{
    config->messageSpeed = messageSpeed;
    config->voiceEnabled = (voiceEnabled != 0);
    config->bgmVolume = bgmVolume;
    config->voiceVolume = voiceVolume;
    config->f10 = (p5 != 0);
    config->difficulty = difficulty;
    config->f18 = (p7 != 0);
}
