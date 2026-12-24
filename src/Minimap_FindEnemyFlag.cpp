#include "game/minimap.h"
#include "game/minimap_funcs.h"

extern "C" {
MinimapMark *Minimap_FindEnemyFlag(MinimapMarks *minimapMarks, int key)
{
    int i;
    if (!minimapMarks)
        return 0;
    for (i = 0; i < minimapMarks->count; i++) {
        if (minimapMarks->marks[i].kind == 8 && minimapMarks->marks[i].flagId == key)
            return &minimapMarks->marks[i];
    }
    return 0;
}
}
