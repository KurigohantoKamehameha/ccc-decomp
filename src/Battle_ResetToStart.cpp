#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/battle_movement.h"

extern "C" {
typedef struct Side {
    void *u[2];
} Side;

void Battle_ResetToStart(Battle *battle)
{
    Side *s = ((Side *)battle->units);
    BattleUnit_SetState((BattleUnitView *)s->u[0], 0, 0);
    BattleUnit_SetState((BattleUnitView *)s->u[1], 0, 0);
    BattleUnit_Show((BattleUnit *)s->u[0], 0, 3, 0);
    BattleUnit_Show((BattleUnit *)s->u[0], 1, 2, 0);
    BattleUnit_Show((BattleUnit *)s->u[0], 0, 0, 0);
    Battle_GetBasePositions(battle, 2, (UnitPosition *)&g_BattleBasePositions[0], (UnitPosition *)&g_BattleBasePositions[1]);
    Battle_PlaceUnits(battle, 2);
}
}
