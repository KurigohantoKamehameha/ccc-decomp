#include "game/dungeon_next_funcs.h"
#include "game/field_funcs.h"
#include "game/objective_timer_globals.h"

#ifdef __cplusplus
extern "C" {
#endif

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
