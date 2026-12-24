#include "game/gallery_funcs.h"

extern "C" {
int Gallery_GetEntry(int a, unsigned int kind, int idx)
{
    int ok;
    int r[2];
    r[0] = 0;
    r[1] = 0;
    ok = Gallery_GetPageTable((GalleryScreen *)a, kind, (GalleryPart **)r, r + 1);
    if (ok == 0 || idx < 0 || r[1] <= idx) {
        return 0;
    }
    return r[0] + idx * 20;
}
}
