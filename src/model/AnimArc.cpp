#include "game/anim_arc_entry_funcs.h"
#include "game/anim_arc_funcs.h"
#include "game/anim_arc_header_funcs.h"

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

int AnimArc_GetEntry(void *a, void *out, int idx)
{
    R8 r;
    AnimArcHeader_Ctor((int *)&r);
    if (!AnimArc_ReadHeader(a, &r))
        return 0;
    return AnimArc_ReadEntry((char *)a, &r, out, idx);
}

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

struct ReadEntryR8 {
    int a;
    int n;
    int w[6];
};

int AnimArc_ReadEntry(char *b, void *r, void *out, int idx)
{
    if (((Blk *)b) && idx >= 0 && idx < ((ReadEntryR8 *)r)->n) {
        B80 *blocks = ((Blk *)b)->b;
        *((B80 *)out) = blocks[idx];
        return 1;
    }
    return 0;
}

struct E {
    int len;
    int w[31];
};

struct Hdr {
    int f0;
    int count;
};

char *AnimArc_GetEntryData(char *base, void *h, int idx)
{
    int len;
    char *ptr;
    if (base && idx >= 0 && idx < ((Hdr *)h)->count) {
        int sum = 0;
        int i = 0;
        for (; i < idx; i++) {
            E e;
            AnimArcEntry_Ctor((int *)&e);
            if (!AnimArc_ReadEntry(base, (Hdr *)h, &e, i))
                return 0;
            sum += e.len;
        }
        int off = ((Hdr *)h)->count * 128 + 0x20;
        len = sum;
        ptr = base + off;
        return len + ptr;
    }
    return 0;
}
