#include "game/game_flag_guard.h"
#include "game/game_flag_guard_funcs.h"

GameFlagGuard *GameFlagGuard_Ctor(GameFlagGuard *guard)
{
    guard->wasSet = 0;
    return guard;
}
