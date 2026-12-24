#include "game/save.h"
#include "game/game_flag_guard.h"

struct S1 { char pad0[0x4]; int f4; };
extern "C" void GameFlagGuard_Set(GameFlagGuard *guard)
{
    guard->wasSet = ((g_GameState.flags & 0x100000) != 0);
    g_GameState.flags = (g_GameState.flags | 0x100000);
}
