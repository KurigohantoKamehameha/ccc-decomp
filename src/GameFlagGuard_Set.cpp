#include "game/save.h"
#include "game/game_flag_guard.h"
#include "game/game_flags.h"
#include "game/game_flag_guard_funcs.h"

void GameFlagGuard_Set(GameFlagGuard *guard)
{
    guard->wasSet = ((g_GameState.flags & GAME_SCREEN_OPEN) != 0);
    g_GameState.flags = (g_GameState.flags | 0x100000);
}
