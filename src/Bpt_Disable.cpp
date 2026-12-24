#include "game/bpt_funcs.h"

extern "C" void *g_Bpt;

void Bpt_Disable(void)
{
    if (g_Bpt)
        Bpt_Reset((Bpt *)g_Bpt);
}
