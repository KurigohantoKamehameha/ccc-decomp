#include "game/mission_funcs.h"
#include "game/mission_globals.h"

int Mission_IsDone(void)
{
    return (*(unsigned int *)&g_Mission) < 1;
}
