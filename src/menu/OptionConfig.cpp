#include "game/option_config.h"
#include "game/option_config_funcs.h"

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

void OptionConfig_Set(OptionConfig *config, int messageSpeed, int voiceEnabled, int bgmVolume, int voiceVolume, int p5,
    int difficulty, int p7)
{
    config->messageSpeed = messageSpeed;
    config->voiceEnabled = (voiceEnabled != 0);
    config->bgmVolume = bgmVolume;
    config->voiceVolume = voiceVolume;
    config->cameraReversed = (p5 != 0);
    config->difficulty = difficulty;
    config->useSavedData = (p7 != 0);
}

struct In {
    int messageSpeed;
    unsigned char voiceEnabled;
    char p5[3];
    int bgmVolume;
    int voiceVolume;
    unsigned char cameraReversed;
    char p11[3];
    int difficulty;
    unsigned char useSavedData;
};

struct Out {
    int messageSpeed, voiceEnabled, bgmVolume, voiceVolume, cameraReversed, difficulty, useSavedData;
};

void OptionConfig_ToSaveConfig(OptionConfig *optionConfig, void *inArg)
{
    Out *out = (Out *)optionConfig;
    In *in = (In *)inArg;
    int a = in->messageSpeed;
    int b = in->voiceEnabled != 0;
    int c = in->bgmVolume;
    int d = in->voiceVolume;
    int e = in->cameraReversed != 0;
    int f = in->difficulty;
    int g = in->useSavedData != 0;
    out->messageSpeed = a;
    out->voiceEnabled = b;
    out->bgmVolume = c;
    out->voiceVolume = d;
    out->cameraReversed = e;
    out->difficulty = f;
    out->useSavedData = g;
}
