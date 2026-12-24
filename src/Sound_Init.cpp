#include "game/sound.h"
#include "game/list_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_system_funcs.h"

struct Chan {
    char pad00[0x14];
    int f10;
    int atracId;
    char pad1C[8];
    int voiceId;
    char pad28[0x18];
};

struct SoundView {
    struct Chan ch[2];
    int pad80;
    struct SoundFade fade[2];
    int notes[0xF1];
    int ids[0x32F6];
    int times[0x32F6];
    char pad[0x19C68 - 0xD040 - 0x32F6 * 4];
    int queueDelay;
    int queuedSe;
    char queuedSingle;
    int queuedFade;
    int queuedVolume;
    int queuedPan;
};

extern "C" {
extern char g_SoundChannelStarted[2];

void Sound_Init(SoundView *s)
{
    int i;
    SoundSystem_Init();
    List_ClearNoFail_089A51C0((ListHead *)s);
    for (i = 0; i < 2; i++) {
        s->ch[i].f10 = -1;
        s->ch[i].atracId = -1;
        s->ch[i].voiceId = -1;
        g_SoundChannelStarted[i] = 0;
        s->fade[i].mode = 2;
        s->fade[i].value = 0.0f;
        s->fade[i].step = 0.0f;
    }
    for (int j = 0; j < 0xF1; j++)
        s->notes[j] = -1;
    for (int k = 0; k < 0x32F6; k++) {
        s->ids[k] = -1;
        s->times[k] = 0;
    }
    s->queueDelay = -1;
    s->queuedSe = -1;
    s->queuedSingle = 0;
    s->queuedFade = 0;
    s->queuedVolume = 0x7F;
    s->queuedPan = 0x40;
}
}
