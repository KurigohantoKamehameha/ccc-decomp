#include "game/minimap.h"

extern "C" {
MinimapMark *Minimap_FindEnemyFlag(MinimapMarks *t, int key)
{
    int i;
    if (!t)
        return 0;
    for (i = 0; i < t->count; i++) {
        if (t->marks[i].kind == 8 && t->marks[i].flagId == key)
            return &t->marks[i];
    }
    return 0;
}
}
