#include "game/option_config_funcs.h"

extern "C" {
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
    Out *o = (Out *)optionConfig;
    In *in = (In *)inArg;
    int a = in->messageSpeed;
    int b = in->voiceEnabled != 0;
    int c = in->bgmVolume;
    int d = in->voiceVolume;
    int e = in->cameraReversed != 0;
    int f = in->difficulty;
    int g = in->useSavedData != 0;
    o->messageSpeed = a;
    o->voiceEnabled = b;
    o->bgmVolume = c;
    o->voiceVolume = d;
    o->cameraReversed = e;
    o->difficulty = f;
    o->useSavedData = g;
}
}
