#ifndef GAME_SOUND_H
#define GAME_SOUND_H

#include "game/vec.h"

typedef struct SoundChannel {
    int f0;
    char pad4[0x18];
    int volume;
    char pad20[0x20];
} SoundChannel;

typedef struct SoundFade {
    int mode;
    float value;
    float step;
    int target;
} SoundFade;

typedef struct Sound {
    void *bankList;
    char pad4[0x8];
    int fC;
    char pad10[0xC];
    int bgmLevel;
    char pad20[0x18];
    char pad38[0x8];
    char pad40[0x1C];
    int voiceLevel;
    char pad60[0x24];
    SoundFade fades[2];
    int banks[241];
    int voiceIds[13046];
    int voiceTimes[13046];
    char pad19C18[0x8];
    Mat44A listenerMatrix;
    unsigned char bgmVolume;
    unsigned char seVolume;
    char pad19C62[0x2];
    int index;
    int queueDelay;
    int queuedSe;
    unsigned char queuedSingle;
    char pad19C71[0x3];
    int queuedFade;
    int queuedVolume;
    int queuedPan;
    void *vtable;
} Sound;

#endif
