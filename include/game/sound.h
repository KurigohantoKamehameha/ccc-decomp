#ifndef GAME_SOUND_H
#define GAME_SOUND_H

#include "game/ref.h"
#include "game/vec.h"
#include "game/atrac.h"

enum SoundChannel {
    CHANNEL_BGM = 0,
    CHANNEL_VOICE = 1
};

enum SoundLevel {
    FULL_VOLUME = 0x7F,
    CENTER_PAN = 0x40
};

enum SoundCount {
    SOUND_CHANNEL_COUNT = 2,
    SE_VOICE_COUNT = 32,
    SE_COUNT = 849,
    SOUND_BANK_COUNT = 241,
    VOICE_COUNT = 13046
};

enum {
    PLAY_VOICE_FAILED = 9999
};

enum SoundFadeMode {
    SOUND_FADE_IN = 0,
    SOUND_FADE_OUT = 1,
    SOUND_FADE_NONE = 2,
    SOUND_FADE_TO_TARGET = 3
};

// Upper half of SeVoice.fade; the lower half counts the frames left.
enum SeFade {
    SE_FADE_TO_TARGET = 1,
    SE_FADE_IN = 2,
    SE_FADE_OUT = 4,
    SE_FADE_NONE = 8,
    SE_FADE_SHIFT = 16
};

typedef struct SoundFade {
    int mode;
    float value;
    float step;
    int target;
} SoundFade;

typedef struct Sound {
    REF(void) bankList;
    Atrac channels[SOUND_CHANNEL_COUNT];
    SoundFade fades[SOUND_CHANNEL_COUNT];
    int banks[SOUND_BANK_COUNT];
    int voiceIds[VOICE_COUNT];
    int voiceTimes[VOICE_COUNT];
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
    REF(void) vtable;
} Sound;

typedef struct SoundBankEntry {
    int f0;
    int f4;
    REF(void) header;
    REF(void) body;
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
    SeVoice voices[SE_VOICE_COUNT];
} SeVoices;

#endif
