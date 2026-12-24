#include "game/game_flag_guard.h"

extern "C" GameFlagGuard *GameFlagGuard_Ctor(GameFlagGuard *guard)
{
    guard->wasSet = 0;
    return guard;
}
