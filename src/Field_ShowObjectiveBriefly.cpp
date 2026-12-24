#include "game/dungeon_next_funcs.h"
#include "game/field_funcs.h"
#include "game/objective_timer_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

void Field_ShowObjectiveBriefly(void)
{
    int temp_v0;

    temp_v0 = DungeonNext_Get();
    if ((temp_v0 != 0) && (g_ObjectiveTimerState != 6) && (DungeonNext_IsShown((DungeonNext *)temp_v0) == 0)) {
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = 6;
        DungeonNext_Show((DungeonNext *)DungeonNext_Get());
    }
}

#ifdef __cplusplus
}
#endif
