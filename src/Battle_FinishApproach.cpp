#include "game/vec.h"
#include "game/battle_unit.h"
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
extern "C" Vec3W g_BattleBasePositions[2];

void Battle_FinishApproach(Battle *battle)
{
    BattleUnit **units = battle->units;
    BattleUnit_SetState((BattleUnitView *)units[0], 0, 0);
    BattleUnit_SetState((BattleUnitView *)units[1], 0, 0);
    Vec3W *pos = g_BattleBasePositions;
    (*(Vec3W *)&units[0]->position) = pos[0];
    (*(Vec3W *)&units[1]->position) = pos[1];
    BattleUnit_Show(units[0], 1, 0, 0);
    BattleUnit_Show(units[0], 1, 3, 0);
}
