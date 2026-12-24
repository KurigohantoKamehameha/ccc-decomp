#include "game/poem.h"
#include "game/poem_funcs.h"
#include "game/poem_globals.h"

void Poem_Detach(void)
{
    if (!(g_PoemCurrent == 0)) {
        g_PoemCurrent->done = 0x1;
    }
    g_PoemCurrent = 0;
    return;
}
