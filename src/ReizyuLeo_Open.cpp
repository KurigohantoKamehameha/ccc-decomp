#include "game/reizyu.h"

extern "C" struct ReizyuLeo *g_ReizyuLeo;
extern "C" void *Mem_New(unsigned);
extern "C" void ReizyuLeo_LoadAssets(struct ReizyuLeo *);

extern "C" bool ReizyuLeo_Open(void)
{
    if (!g_ReizyuLeo) {
        struct ReizyuLeo *r = 0;
        struct ReizyuLeo *p = (struct ReizyuLeo *)Mem_New(0xB0);
        if (p) {
            ReizyuLeo_LoadAssets(p);
            r = p;
        }
        g_ReizyuLeo = r;
    }
    return g_ReizyuLeo != 0;
}
