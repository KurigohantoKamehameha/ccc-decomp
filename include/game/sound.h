#ifndef GAME_SOUND_H
#define GAME_SOUND_H

#include "game/vec.h"
#include "game/atrac.h"

typedef struct SoundFade {
    int mode;
    float value;
    float step;
    int target;
} SoundFade;

typedef struct Sound {
    void *bankList;
    Atrac channels[2];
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

typedef struct SoundBankEntry {
    int f0;
    int f4;
    void *header;
    void *body;
    int id;
} SoundBankEntry;

typedef struct SeVoice {
    int bank;
    int program;
    int tone;
    int serial;
    int handle;
    int fade;
    float current;
    float step;
    unsigned char used;
    char pad21[0x3];
    int f24;
    unsigned char volume;
    unsigned char targetVolume;
    unsigned char startVolume;
    char pad2B;
} SeVoice;

typedef struct SeVoices {
    int thread;
    int serial;
    SeVoice voices[32];
} SeVoices;

#endif
