#include "game/bpt.h"

extern "C" Bpt *g_Bpt;

extern "C" void Bpt_Delete(void)
{
    if (g_Bpt) {
        g_Bpt->done = 1;
        g_Bpt = 0;
    }
}
