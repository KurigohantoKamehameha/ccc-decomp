#include "game/poem_funcs.h"
#include "game/poem_globals.h"

int Poem_IsOpen(void)
{
    return g_PoemCurrent != 0;
}
