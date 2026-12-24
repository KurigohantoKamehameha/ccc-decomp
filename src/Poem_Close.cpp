#include "game/poem_task.h"
#include "game/poem_funcs.h"

extern "C" PoemTask *g_Poem;

void Poem_Close(void)
{
    if (g_Poem) {
        g_Poem->done = 1;
        g_Poem = 0;
    }
}
