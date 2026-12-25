#include "game/game_flag_guard.h"
#include "game/game_flag_guard_funcs.h"
#include "game/game_flags.h"
#include "game/mem_funcs.h"
#include "game/save.h"

GameFlagGuard *GameFlagGuard_Ctor(GameFlagGuard *guard)
{
    guard->wasSet = 0;
    return guard;
}

void GameFlagGuard_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

void GameFlagGuard_Set(GameFlagGuard *guard)
{
    guard->wasSet = ((g_GameState.flags & GAME_SCREEN_OPEN) != 0);
    g_GameState.flags = (g_GameState.flags | 0x100000);
}

void GameFlagGuard_Restore(unsigned char *arg0)
{
    if (*arg0 == 0) {
        g_GameState.flags = (int)(g_GameState.flags & 0xFFEFFFFF);
    }
}
