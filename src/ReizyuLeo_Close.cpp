#include "game/reizyu.h"
#include "game/reizyu_leo_funcs.h"
#include "game/reizyu_leo_globals.h"

void ReizyuLeo_Close(ReizyuLeo *reizyuLeo)
{
    if (g_ReizyuLeo != 0) {
        g_ReizyuLeo->done = 1;
    }
    g_ReizyuLeo = 0;
}
