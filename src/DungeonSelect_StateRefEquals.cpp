#include "game/dungeon_select_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
int DungeonSelect_StateRefEquals(void *arg0, const MethodPtr *methodPtr)
{
    int var_a2;

    var_a2 = 0;
    if (((*(short *)((char *)arg0 + 2)) == (*(short *)((char *)methodPtr + 2))) &&
        ((*(short *)((char *)arg0 + 0)) == (*(short *)((char *)methodPtr + 0))) &&
        ((*(int *)((char *)arg0 + 4)) == (*(int *)((char *)methodPtr + 4)))) {
        var_a2 = 1;
    }
    return var_a2 & 0xFF;
}

#ifdef __cplusplus
}
#endif
