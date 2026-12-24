#include "game/reizyu.h"
#include "game/reizyu_funcs.h"
#include "game/reizyu_globals.h"

void Reizyu_Close(Reizyu *reizyu)
{
    if (g_Reizyu != 0) {
        g_Reizyu->done = 1;
    }
    g_Reizyu = 0;
}
