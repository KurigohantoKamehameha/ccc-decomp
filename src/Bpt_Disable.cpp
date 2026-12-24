#include "game/bpt_funcs.h"
#include "game/bpt_globals.h"

void Bpt_Disable(void)
{
    if (g_Bpt)
        Bpt_Reset((Bpt *)g_Bpt);
}
