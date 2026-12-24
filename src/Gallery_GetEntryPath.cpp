#include "game/gallery_funcs.h"

struct S1 {
    char pad0[0x4];
    int path;
};

int Gallery_GetEntryPath(int p0, int arg1, int arg2)
{
    S1 *r0 = (S1 *)Gallery_GetEntry(p0, arg1, arg2);
    int r1 = Gallery_CheckEntryFlags(p0, (int)r0);
    if (r1 == 0) {
        return 0;
    }
    return r0->path;
}
