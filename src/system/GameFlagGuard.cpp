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

void GameFlagGuard_Dtor(void *guard, int flag)
{
    if (guard && (flag & 1))
        Mem_Free(guard);
}

void GameFlagGuard_Set(GameFlagGuard *guard)
{
    guard->wasSet = ((g_GameState.flags & GAME_SCREEN_OPEN) != 0);
    g_GameState.flags = (g_GameState.flags | GAME_SCREEN_OPEN);
}

void GameFlagGuard_Restore(unsigned char *wasSet)
{
    if (*wasSet == 0) {
        g_GameState.flags = (int)(g_GameState.flags & ~GAME_SCREEN_OPEN);
    }
}
