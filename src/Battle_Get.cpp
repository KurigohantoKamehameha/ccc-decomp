#include "game/battle.h"

struct Battle;

extern "C" Battle *Battle_Get(void)
{
    return (Battle *)g_Battle;
}
