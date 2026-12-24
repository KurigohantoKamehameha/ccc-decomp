#include "game/mission.h"

extern "C" Mission *g_Mission;

extern "C" void Mission_Close(void)
{
    if (g_Mission) {
        g_Mission->done = 1;
        g_Mission = 0;
    }
}
