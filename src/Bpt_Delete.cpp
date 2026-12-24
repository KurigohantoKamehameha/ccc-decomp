#include "game/bpt.h"
#include "game/bpt_funcs.h"
#include "game/bpt_globals.h"

void Bpt_Delete(void)
{
    if (g_Bpt) {
        g_Bpt->done = 1;
        g_Bpt = 0;
    }
}
