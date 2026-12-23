#include "game/funcs.h"
typedef struct Sound { void *buf; char pad[0x19C80 - 4]; void *vt; } Sound;
extern void *D_08A2D098[];
extern Sound *g_Sound;
void Sound_ReleaseAllBanks(Sound *);
void Sound_CloseStreams(Sound *);
void Sound_Shutdown(Sound *);
void List_ClearNoFail_089A51C0(Sound *);
void Sound_Dtor(Sound *s, int flag)
{
    if (s) {
        s->vt = D_08A2D098;
        Sound_ReleaseAllBanks(s);
        Sound_CloseStreams(s);
        g_Sound = 0;
        Sound_Shutdown(s);
        List_ClearNoFail_089A51C0(s);
        if (s->buf) Mem_Free(s->buf);
        if (flag & 1) Mem_Free(s);
    }
}
