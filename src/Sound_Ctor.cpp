#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/sound_funcs.h"

extern "C" {
typedef struct Node {
    struct Node *next;
    struct Node *prev;
    int data;
} Node;

typedef struct Sound {
    Node *list;
    char channels[0x80];
    int fades[8];
    char banks[0x3C4];
    char voiceIds[0xCBD8];
    char voiceTimes[0xCBD8];
    char pad[0x19C60 - 0x19C18];
    unsigned char bgmVolume;
    unsigned char seVolume;
    char pad2[2];
    int index;
    char pad3[0x19C80 - 0x19C68];
    void *vt;
} Sound;

extern void *Sound_vtable[];
extern Sound *g_Sound;

Sound *Sound_Ctor(Sound *sound)
{
    Node *n;

    sound->vt = Sound_vtable;
    sound->list = 0;
    n = (Node *)Mem_New(sizeof(Node));
    n->next = n;
    n->prev = n;
    sound->list = n;
    bzero(sound->channels, sizeof(sound->channels));
    {
        int *p = sound->fades;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
    }
    bzero(sound->banks, sizeof(sound->banks));
    bzero(sound->voiceIds, sizeof(sound->voiceIds));
    bzero(sound->voiceTimes, sizeof(sound->voiceTimes));
    sound->bgmVolume = 10;
    sound->seVolume = 10;
    sound->index = 0;
    g_Sound = sound;
    Sound_Init((SoundView *)sound);
    return sound;
}
}
