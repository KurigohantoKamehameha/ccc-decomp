#include "game/anim_arc_funcs.h"

struct R8 {
    int w[8];
};

int AnimArc_ReadHeader(const void *s, void *d)
{
    if ((const R8 *)s) {
        *((R8 *)d) = *((const R8 *)s);
        return 1;
    }
    return 0;
}
