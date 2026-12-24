#include "game/actor_funcs.h"
#include "game/objective_timer_funcs.h"
#include "game/save.h"

extern "C" {

unsigned int ObjectiveTimer_IsPlayerMoving(void)
{
    int iVar1;

    iVar1 = (int)Actor_FindByKind(0);
    if (((iVar1 == 0) || ((*(int *)&g_GameState) != 0)) || ((*(int *)(iVar1 + 0x2c) != 1 && (*(int *)(iVar1 + 0x2c) != 2)))) {
        return 0;
    }
    return 1;
}
}
