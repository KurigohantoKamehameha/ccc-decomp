#include "game/funcs.h"
#include "game/minimap.h"
extern "C" unsigned char g_MinimapLoaded;
extern "C" int __vec_delete(int, int, int, int, int, int);
extern "C" int Minimap_ClearEnemyFlags();

extern "C" int Minimap_Release(MinimapMarks *minimapMarks)
{
    if (!(((int)minimapMarks->marks) == 0)) {
        __vec_delete(((int)minimapMarks->marks), -1, 0x30, 0, 0x1, 0);
        minimapMarks->marks = 0;
    }
    File_Free(((int)minimapMarks->offsets));
    int r2 = Minimap_ClearEnemyFlags();
    g_MinimapLoaded = 0;
    return r2;
}
