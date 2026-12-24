#include "game/anim_arc_entry_funcs.h"
#include "game/anim_arc_funcs.h"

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
