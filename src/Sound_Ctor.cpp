#include "game/funcs.h"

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
void bzero(void *, int);
void Sound_Init(Sound *);

Sound *Sound_Ctor(Sound *s)
{
    Node *n;

    s->vt = Sound_vtable;
    s->list = 0;
    n = (Node *)Mem_New(sizeof(Node));
    n->next = n;
    n->prev = n;
    s->list = n;
    bzero(s->channels, sizeof(s->channels));
    {
        int *p = s->fades;
        p[0] = 0;
        p[1] = 0;
        p[2] = 0;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = 0;
        p[7] = 0;
    }
    bzero(s->banks, sizeof(s->banks));
    bzero(s->voiceIds, sizeof(s->voiceIds));
    bzero(s->voiceTimes, sizeof(s->voiceTimes));
    s->bgmVolume = 10;
    s->seVolume = 10;
    s->index = 0;
    g_Sound = s;
    Sound_Init(s);
    return s;
}
}
