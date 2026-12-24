#include "game/reizyu.h"
#include "game/mem_funcs.h"
#include "game/reizyu_leo_funcs.h"

extern "C" struct ReizyuLeo *g_ReizyuLeo;

bool ReizyuLeo_Open(void)
{
    if (!g_ReizyuLeo) {
        struct ReizyuLeo *r = 0;
        struct ReizyuLeo *p = (struct ReizyuLeo *)Mem_New(0xB0);
        if (p) {
            ReizyuLeo_LoadAssets((int)p);
            r = p;
        }
        g_ReizyuLeo = r;
    }
    return g_ReizyuLeo != 0;
}
