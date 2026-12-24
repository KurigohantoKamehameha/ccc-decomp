#include "game/anim_arc_funcs.h"
#include "game/anim_arc_header_funcs.h"

struct R8 {
    int w[8];
};

int AnimArc_GetEntry(void *a, void *out, int idx)
{
    R8 r;
    AnimArcHeader_Ctor((int *)&r);
    if (!AnimArc_ReadHeader(a, &r))
        return 0;
    return AnimArc_ReadEntry((char *)a, &r, out, idx);
}
