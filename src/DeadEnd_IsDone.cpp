#include "game/dead_end_funcs.h"

extern "C" int g_DeadEnd;

int DeadEnd_IsDone(void)
{
    if (g_DeadEnd != 0) {
        return 0;
    }
    return 1;
}
