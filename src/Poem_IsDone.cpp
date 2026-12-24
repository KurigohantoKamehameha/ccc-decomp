#include "game/poem_funcs.h"
#include "game/poem_globals.h"

int Poem_IsDone(void)
{
    return (*(unsigned int *)&g_Poem) < 1;
}
