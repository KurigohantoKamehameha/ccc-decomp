#include "game/dungeon_next_funcs.h"
#include "game/field_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_ObjectiveTimerState;
extern int g_ObjectiveTimerCount;
extern int g_ObjectiveTimerLimit;

void Field_HideObjective(void)
{
    g_ObjectiveTimerCount = 0;
    g_ObjectiveTimerLimit = 0;
    g_ObjectiveTimerState = 0;
    DungeonNext_Hide((DungeonNext *)DungeonNext_Get());
}

#ifdef __cplusplus
}
#endif
