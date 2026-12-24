#include "game/dungeon_next_funcs.h"
#include "game/field_funcs.h"
#include "game/objective_timer_funcs.h"

extern "C" {
extern int g_ObjectiveTimerState;
extern int g_ObjectiveTimerCount;
extern int g_ObjectiveTimerLimit;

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
}
