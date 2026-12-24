#include "game/sound.h"
#include "game/list_funcs.h"
#include "game/mem_funcs.h"
#include "game/sound_globals.h"

extern "C" {
extern void *Sound_vtable[];
void Sound_ReleaseAllBanks(Sound *);
void Sound_CloseStreams(Sound *);
void Sound_Shutdown(Sound *);

void Sound_Dtor(Sound *s, int flag)
{
    if (s) {
        s->vtable = Sound_vtable;
        Sound_ReleaseAllBanks(s);
        Sound_CloseStreams(s);
        g_Sound = 0;
        Sound_Shutdown(s);
        List_ClearNoFail_089A51C0((ListHead *)s);
        if (s->bankList)
            Mem_Free(s->bankList);
        if (flag & 1)
            Mem_Free(s);
    }
}
}
