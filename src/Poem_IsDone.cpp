#include "game/poem_funcs.h"

extern "C" unsigned int g_Poem;

int Poem_IsDone(void)
{
    return g_Poem < 1;
}
