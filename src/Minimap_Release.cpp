#include "game/minimap.h"
#include "game/file_funcs.h"
#include "game/minimap_funcs.h"
extern "C" unsigned char g_MinimapLoaded;
extern "C" int __vec_delete(int, int, int, int, int, int);

int Minimap_Release(MinimapMarks *minimapMarks)
{
    if (!(((int)minimapMarks->marks) == 0)) {
        __vec_delete(((int)minimapMarks->marks), -1, 0x30, 0, 0x1, 0);
        minimapMarks->marks = 0;
    }
    File_Free(minimapMarks->offsets);
    int r2 = Minimap_ClearEnemyFlags();
    g_MinimapLoaded = 0;
    return r2;
}
