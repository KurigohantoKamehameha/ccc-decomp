#include "game/poem_task.h"
#include "game/poem_funcs.h"
#include "game/poem_globals.h"

void Poem_Close(void)
{
    if (g_Poem) {
        g_Poem->done = 1;
        g_Poem = 0;
    }
}
