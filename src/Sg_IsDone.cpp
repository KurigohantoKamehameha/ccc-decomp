#include "game/sg_funcs.h"
#include "game/sg_globals.h"

int Sg_IsDone(void)
{
    return (*(unsigned int *)&g_Sg) < 1;
}
