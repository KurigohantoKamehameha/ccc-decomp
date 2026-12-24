#include "game/reizyu.h"

extern "C" ReizyuLeo *g_ReizyuLeo;

extern "C" void ReizyuLeo_Close(ReizyuLeo *reizyuLeo)
{
    if (g_ReizyuLeo != 0) {
        g_ReizyuLeo->done = 1;
    }
    g_ReizyuLeo = 0;
}
