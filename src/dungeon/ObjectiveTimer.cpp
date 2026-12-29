#include "game/actor_kinds.h"
#include "game/actor_funcs.h"
#include "game/dungeon_next_funcs.h"
#include "game/field_funcs.h"
#include "game/objective_timer_funcs.h"
#include "game/objective_timer_globals.h"
#include "game/save.h"

unsigned int ObjectiveTimer_IsPlayerMoving(void)
{
    int iVar1;

    iVar1 = (int)Actor_FindByKind(ACTOR_KIND_PLAYER);
    if (((iVar1 == 0) || ((*(int *)&g_GameState) != 0)) ||
        ((*(int *)(iVar1 + 0x2c) != 1 && (*(int *)(iVar1 + 0x2c) != 2)))) {
        return 0;
    }
    return 1;
}

void ObjectiveTimer_Update(void)
{
    switch (g_ObjectiveTimerState) {
    case 0:
        g_ObjectiveTimerState = 1;
        break;
    case 1:
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0x3C;
        g_ObjectiveTimerState = 2;
        break;
    case 2:
        if (ObjectiveTimer_IsPlayerMoving()) {
            g_ObjectiveTimerState = 1;
            break;
        }
        if (g_ObjectiveTimerCount <= g_ObjectiveTimerLimit) {
            g_ObjectiveTimerCount++;
            break;
        }
        Field_ShowObjective();
        break;
    case 3:
        if (ObjectiveTimer_IsPlayerMoving()) {
            DungeonNext_Hide((DungeonNext *)DungeonNext_Get());
            g_ObjectiveTimerCount = 0;
            g_ObjectiveTimerLimit = 0x1E;
            g_ObjectiveTimerState = 4;
        }
        break;
    case 4:
        if (g_ObjectiveTimerCount <= g_ObjectiveTimerLimit) {
            g_ObjectiveTimerCount++;
            break;
        }
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0;
        g_ObjectiveTimerState = 5;
        break;
    case 5:
        g_ObjectiveTimerState = 1;
        break;
    case 6:
        g_ObjectiveTimerCount = 0;
        g_ObjectiveTimerLimit = 0x5A;
        g_ObjectiveTimerState = 7;
        break;
    case 7:
        if (g_ObjectiveTimerCount <= g_ObjectiveTimerLimit) {
            g_ObjectiveTimerCount++;
            break;
        }
        {
            int x = DungeonNext_Get();
            if (x) {
                DungeonNext_Hide((DungeonNext *)x);
            }
            g_ObjectiveTimerCount = 0;
            g_ObjectiveTimerLimit = 0;
            g_ObjectiveTimerState = 1;
        }
        break;
    }
}
