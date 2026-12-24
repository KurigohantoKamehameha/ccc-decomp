#include "game/dead_end_funcs.h"
#include "game/dead_end_globals.h"

int DeadEnd_IsDone(void)
{
    if (g_DeadEnd != 0) {
        return 0;
    }
    return 1;
}
