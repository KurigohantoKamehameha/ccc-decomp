#include "game/game_flag_guard_funcs.h"
#include "game/mem_funcs.h"

void GameFlagGuard_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}
