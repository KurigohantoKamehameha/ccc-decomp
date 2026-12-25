#include "game/anim_arc_entry_funcs.h"
#include "game/anim_arc_funcs.h"
#include "game/anim_arc_header_funcs.h"

struct AnimArcHeader {
    int f0;
    int count;
    int w[6];
};

struct AnimArcEntry {
    int len;
    int w[31];
};

int AnimArc_ReadHeader(const void *src, void *dst)
{
    if ((const AnimArcHeader *)src) {
        *((AnimArcHeader *)dst) = *((const AnimArcHeader *)src);
        return 1;
    }
    return 0;
}

int AnimArc_GetEntry(void *arc, void *out, int index)
{
    AnimArcHeader header;
    AnimArcHeader_Ctor((int *)&header);
    if (!AnimArc_ReadHeader(arc, &header))
        return 0;
    return AnimArc_ReadEntry((char *)arc, &header, out, index);
}

int AnimArc_ReadEntry(char *base, void *header, void *out, int index)
{
    if (base && index >= 0 && index < ((AnimArcHeader *)header)->count) {
        AnimArcEntry *blocks = (AnimArcEntry *)(base + sizeof(AnimArcHeader));
        *((AnimArcEntry *)out) = blocks[index];
        return 1;
    }
    return 0;
}

char *AnimArc_GetEntryData(char *base, void *header, int index)
{
    int len;
    char *ptr;
    if (base && index >= 0 && index < ((AnimArcHeader *)header)->count) {
        int offset = 0;
        int i = 0;
        for (; i < index; i++) {
            AnimArcEntry entry;
            AnimArcEntry_Ctor((int *)&entry);
            if (!AnimArc_ReadEntry(base, header, &entry, i))
                return 0;
            offset += entry.len;
        }
        int off = ((AnimArcHeader *)header)->count * sizeof(AnimArcEntry) + sizeof(AnimArcHeader);
        len = offset;
        ptr = base + off;
        return len + ptr;
    }
    return 0;
}
