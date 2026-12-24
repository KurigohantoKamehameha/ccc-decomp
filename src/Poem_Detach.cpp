#include "game/poem.h"

extern "C" Poem *g_PoemCurrent;

extern "C" void Poem_Detach(void)
{
    if (!(g_PoemCurrent == 0)) {
        g_PoemCurrent->done = 0x1;
    }
    g_PoemCurrent = 0;
    return;
}
