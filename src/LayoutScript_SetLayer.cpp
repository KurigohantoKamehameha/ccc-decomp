#include "game/layout_script_funcs.h"

struct S1 {
    char pad0[0xD0];
    int layer;
};

void LayoutScript_SetLayer(void *p0Arg, int p1, int arg2)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p0 != 0) {
        p0->layer = p1;
        return;
    }
}
