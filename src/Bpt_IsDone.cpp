#include "game/bpt_funcs.h"

extern "C" void *g_Bpt;

void Bpt_IsDone(void)
{
    if (g_Bpt)
        Bpt_StartClose((Bpt *)g_Bpt);
}
