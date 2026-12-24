#include "game/mission.h"
#include "game/mission_funcs.h"

extern "C" Mission *g_Mission;

void Mission_Close(void)
{
    if (g_Mission) {
        g_Mission->done = 1;
        g_Mission = 0;
    }
}
