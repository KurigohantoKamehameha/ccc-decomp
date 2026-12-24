#include "game/mission.h"
#include "game/mission_funcs.h"
#include "game/mission_globals.h"

void Mission_Close(void)
{
    if (g_Mission) {
        g_Mission->done = 1;
        g_Mission = 0;
    }
}
