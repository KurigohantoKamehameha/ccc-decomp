#include "game/bpt_funcs.h"
#include "game/bpt_globals.h"

void Bpt_IsDone(void)
{
    if (g_Bpt)
        Bpt_StartClose((Bpt *)g_Bpt);
}
