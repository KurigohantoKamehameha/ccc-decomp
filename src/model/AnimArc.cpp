#include "game/anim_arc_entry_funcs.h"
#include "game/anim_arc_funcs.h"
#include "game/anim_arc_header_funcs.h"

struct R8 {
    int w[8];
};

int AnimArc_ReadHeader(const void *src, void *dst)
{
    if ((const R8 *)src) {
        *((R8 *)dst) = *((const R8 *)src);
        return 1;
    }
    return 0;
}

int AnimArc_GetEntry(void *arc, void *out, int index)
{
    R8 header;
    AnimArcHeader_Ctor((int *)&header);
    if (!AnimArc_ReadHeader(arc, &header))
        return 0;
    return AnimArc_ReadEntry((char *)arc, &header, out, index);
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

int AnimArc_ReadEntry(char *base, void *header, void *out, int index)
{
    if (((Blk *)base) && index >= 0 && index < ((ReadEntryR8 *)header)->n) {
        B80 *blocks = ((Blk *)base)->b;
        *((B80 *)out) = blocks[index];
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

char *AnimArc_GetEntryData(char *base, void *header, int index)
{
    int len;
    char *ptr;
    if (base && index >= 0 && index < ((Hdr *)header)->count) {
        int offset = 0;
        int i = 0;
        for (; i < index; i++) {
            E entry;
            AnimArcEntry_Ctor((int *)&entry);
            if (!AnimArc_ReadEntry(base, (Hdr *)header, &entry, i))
                return 0;
            offset += entry.len;
        }
        int off = ((Hdr *)header)->count * 128 + 0x20;
        len = offset;
        ptr = base + off;
        return len + ptr;
    }
    return 0;
}
