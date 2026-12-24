#include "game/poem_task.h"

extern "C" PoemTask *g_Poem;

extern "C" void Poem_Close(void)
{
    if (g_Poem) {
        g_Poem->done = 1;
        g_Poem = 0;
    }
}
