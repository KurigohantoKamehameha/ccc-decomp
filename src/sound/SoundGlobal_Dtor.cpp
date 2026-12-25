#include "game/mem_funcs.h"
#include "game/sound_global_funcs.h"

void SoundGlobal_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
