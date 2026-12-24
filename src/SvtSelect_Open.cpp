#include "game/svt_select.h"

extern "C" struct SvtSelect *g_SvtSelect;
extern "C" void *Mem_New(unsigned);
extern "C" void SvtSelect_Ctor(struct SvtSelect *);

extern "C" bool SvtSelect_Open(void)
{
    if (!g_SvtSelect) {
        struct SvtSelect *r = 0;
        struct SvtSelect *p = (struct SvtSelect *)Mem_New(0x210);
        if (p) {
            SvtSelect_Ctor(p);
            r = p;
        }
        g_SvtSelect = r;
    }
    return g_SvtSelect != 0;
}
