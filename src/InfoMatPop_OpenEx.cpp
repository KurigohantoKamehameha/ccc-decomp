#include "game/info_mat_pop_funcs.h"
#include "game/mem_funcs.h"
#include "game/info_mat_pop_globals.h"

struct T;

void InfoMatPop_OpenEx(int kind, int selection)
{
    if (!g_InfoMatPop && selection > 0) {
        T *r = 0;
        T *p = (T *)Mem_New(0x230);
        if (p) {
            InfoMatPop_Ctor((InfoMatPop *)p, kind, selection, 1);
            r = p;
        }
        g_InfoMatPop = (InfoMatPop *)r;
    }
}
