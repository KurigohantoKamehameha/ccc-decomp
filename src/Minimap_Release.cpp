#include "game/funcs.h"
#include "game/minimap.h"
extern "C" unsigned char g_MinimapLoaded;
extern "C" int __vec_delete(int, int, int, int, int, int);
extern "C" int Minimap_ClearEnemyFlags();

extern "C" int Minimap_Release(MinimapMarks *p0)
{
    if (!(((int)p0->marks) == 0)) {
        __vec_delete(((int)p0->marks), -1, 0x30, 0, 0x1, 0);
        p0->marks = 0;
    }
    File_Free(((int)p0->offsets));
    int r2 = Minimap_ClearEnemyFlags();
    g_MinimapLoaded = 0;
    return r2;
}
