#include "game/anim_arc_funcs.h"

struct P {
    int a, b;
};

struct B80 {
    P e[16];
};

struct Blk {
    int pad[8];
    B80 b[1];
};

struct R8 {
    int a;
    int n;
    int w[6];
};

int AnimArc_ReadEntry(char *b, void *r, void *out, int idx)
{
    if (((Blk *)b) && idx >= 0 && idx < ((R8 *)r)->n) {
        B80 *blocks = ((Blk *)b)->b;
        *((B80 *)out) = blocks[idx];
        return 1;
    }
    return 0;
}
