#include "game/bpt.h"
#include "game/bpt_funcs.h"

extern "C" Bpt *g_Bpt;

void Bpt_Delete(void)
{
    if (g_Bpt) {
        g_Bpt->done = 1;
        g_Bpt = 0;
    }
}
