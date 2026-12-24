#include "game/svt_select.h"
#include "game/mem_funcs.h"
#include "game/svt_select_funcs.h"

extern "C" struct SvtSelect *g_SvtSelect;

bool SvtSelect_Open(void)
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
