#include "game/se_funcs.h"
#include "game/se_voice_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

typedef struct SeEnt {
    int bank;
    int id;
    int prio;
} SeEnt;

extern "C" {
extern SeEnt g_SeTable[];
}

int Se_Play(int se)
{
    if (se < 0)
        return 0;
    return Sound_PlaySe((Sound *)g_Sound, g_SeTable[se].bank, g_SeTable[se].id, g_SeTable[se].prio, 1, 0, 0x7F, 0x40);
}

int Se_IsPlaying(int id)
{
    return SeVoice_IsPlaying(id);
}
