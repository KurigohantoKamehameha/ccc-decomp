#include "game/dungeon_next_funcs.h"
#include "game/field_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
extern int g_ObjectiveTimerState;
extern int g_ObjectiveTimerCount;
extern int g_ObjectiveTimerLimit;

void Field_ShowObjective(void)
{
    int temp_v0;

    temp_v0 = DungeonNext_Get();
    if ((temp_v0 != 0) && (g_ObjectiveTimerState != 3) && (DungeonNext_IsShown((DungeonNext *)temp_v0) == 0)) {
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = 3;
        DungeonNext_Show((DungeonNext *)DungeonNext_Get());
    }
}

#ifdef __cplusplus
}
#endif
