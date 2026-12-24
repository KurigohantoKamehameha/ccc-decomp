#include "game/dungeon_damage_funcs.h"
#include "game/task_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int DungeonDamage_vtable;

void *DungeonDamage_Ctor(void *arg0)
{
    Task_Ctor((Task *)arg0, 0);
    (*(int **)((char *)arg0 + 0x44)) = &DungeonDamage_vtable;
    return arg0;
}

#ifdef __cplusplus
}
#endif
